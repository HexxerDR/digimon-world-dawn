/* dwc_http of the DWC library (NitroDWC): the HTTP client of the authentication: makes a request, runs it in a thread over CPS (with
 * SSL for https) and takes the answer apart.
 * Our own C, except 02098AB8, 02098B4C, 02098B8C (public code of hgss, lib/NitroDWC/src/auth_netcheck.c) and 02098EE4, 020991A8,
 * 02099268, 020992A8, 02099318, 02099BA0 (hgss, lib/NitroDWC/src/auth_http.c). Types and public functions from the headers of ntrtwl
 * (auth/dwc_http.h), names of the private functions after pokebw2, lib/dwc/src/auth/dwc_http_client.c. The names passed to alloc and
 * free are cast because their public type (auth/util_alloc.h) takes an unsigned long; the ROM passes texts. */
#include <nitro.h>
#include <nitroWiFi.h>
#include <stdlib.h>
#include <string.h>
#include <auth/dwc_http.h>
#include <auth/dwc_rootcert.h>

static void DWCi_Http_Thread(void * arg);
static BOOL DWCi_Http_Yield(DWCHttp * http);
static void DWCi_Http_InitCpsSocket(DWCHttp * http);
static CPSInAddr DWCi_Http_Resolve(DWCHttp * http);
static BOOL DWCi_Http_CheckHeaderReceived(DWCHttp * http);
static DWCHttpError DWCi_Http_WriteBasicHeader(DWCHttp * http);
static int DWCi_Http_CPSCallback(int result, CPSSslConnection * con, int level);
static BOOL DWCi_Http_AllocBuffer(DWCHttp * http, DWCHttpBuffer * buf, u32 size);
static void DWCi_Http_FreeBuffer(DWCHttp * http, DWCHttpBuffer * buf);
static BOOL DWCi_Http_ReallocBuffer(DWCHttp * http, DWCHttpBuffer * buf, int grow);
static BOOL DWCi_Http_SetHostinfo(DWCHttp * http, const char * url);
static BOOL DWCi_Http_AddResult(DWCHttp * http, DWCHttpParseResult * result, const char * label, const char * value);
static void DWCi_Http_DestroyResult(DWCHttp * http, DWCHttpLabelValue * array_entry, int len);

static BOOL DWCi_HttpTestServer;

static CPSCaInfo * DWCi_NasRootCerts[11] = {
    &DWCi_RootCertVeriSignClass3G3,
    &DWCi_RootCertVeriSignClass3G2,
    &DWCi_RootCertVeriSignClass3,
    &DWCi_RootCertRsaSecureServer,
    &DWCi_RootCertGlobalSign,
    &DWCi_RootCertGteCyberTrustGlobal,
    &DWCi_RootCertGteCyberTrust,
    &DWCi_RootCertBaltimoreCyberTrust,
    &DWCi_RootCertThawteServer,
    &DWCi_RootCertThawtePremiumServer,
    &DWCi_RootCertNintendo,
};

DWCHttpError DWC_Http_Create (DWCHttp * http, DWCHttpParam * param)
{
    DWCAuthAlloc alloc = param->alloc;

    MI_CpuClear8(http, sizeof(DWCHttp));
    http->content_len = -1;
    http->receivedbody_len = -1;
    http->param = *param;
    http->lowrecvbuf = alloc((unsigned long)"ALLOC http->lowrecvbuf", 2920);
    if (!http->lowrecvbuf) {
        http->error = DWCHTTP_E_MEMERR;
        return DWCHTTP_E_MEMERR;
    }
    http->lowsendbuf = alloc((unsigned long)"ALLOC http->lowsendbuf", 1514);
    if (!http->lowsendbuf) {
        http->error = DWCHTTP_E_MEMERR;
        return DWCHTTP_E_MEMERR;
    }
    if (!DWCi_Http_AllocBuffer(http, &http->rep, http->param.len_recvbuf)) {
        http->error = DWCHTTP_E_MEMERR;
        return DWCHTTP_E_MEMERR;
    }
    if (!DWCi_Http_SetHostinfo(http, param->url)) {
        http->error = DWCHTTP_E_MEMERR;
        return DWCHTTP_E_MEMERR;
    }
    http->error = DWCi_Http_WriteBasicHeader(http);
    if (http->error == DWCHTTP_E_NOERR) {
        http->initflag = 0xff;
    }
    return http->error;
}

DWCHttpError DWC_Http_FinishHeader (DWCHttp * http)
{
    char temp[8];
    u32 len;

    if (DWC_Http_Add_HeaderItem(http, "Connection", "close") != DWCHTTP_E_NOERR) {
        return DWCHTTP_E_MEMERR;
    }
    len = strlen(strstr(http->req.buffer, "\r\n\r\n") + 4);
    if (len != 0) {
        OS_SNPrintf(temp, 7, "%d", len);
        if (DWC_Http_Add_HeaderItem(http, "Content-Length", temp) != DWCHTTP_E_NOERR) {
            return DWCHTTP_E_MEMERR;
        }
    }
    return DWCHTTP_E_NOERR;
}

void DWC_Http_StartThread (DWCHttp * http, u32 prio)
{
    http->abort = FALSE;
    OS_InitMutex(&http->mutex);
    OS_InitMutex(&http->content_len_mutex);
    if (http->param.ignoreca == TRUE) {
        DWCi_HttpTestServer = TRUE;
    } else {
        DWCi_HttpTestServer = FALSE;
    }
    if (http->thread.id && !OS_IsThreadTerminated(&http->thread)) {
        return;
    }
    OS_CreateThread(&http->thread, DWCi_Http_Thread, http, http->stack + DWCHTTP_STACKSIZE, DWCHTTP_STACKSIZE, prio);
    OS_WakeupThreadDirect(&http->thread);
}

void DWC_Http_Abort (DWCHttp * http)
{
    if (http->initflag != 0xff) {
        return;
    }
    OS_LockMutex(&http->mutex);
    http->abort = TRUE;
    OS_UnlockMutex(&http->mutex);
    if (http->thread.id) {
        OS_JoinThread(&http->thread);
    }
}

/* FALSE once the request was cancelled, otherwise it sleeps 10 ms */
static BOOL DWCi_Http_Yield (DWCHttp * http)
{
    if (http->ssl_enabled == TRUE) {
        OS_GetLowEntropyData(http->lowentropydata);
        CPS_SslAddRandomSeed(http->lowentropydata, sizeof(http->lowentropydata));
    }
    OS_LockMutex(&http->mutex);
    if (http->abort == TRUE) {
        OS_UnlockMutex(&http->mutex);
        return FALSE;
    }
    OS_UnlockMutex(&http->mutex);
    OS_Sleep(10);
    return TRUE;
}

static void DWCi_Http_InitCpsSocket (DWCHttp * http)
{
    MI_CpuClear8(&http->soc, sizeof(CPSSoc));
    http->soc.rcvbuf.size = 2920;
    http->soc.rcvbuf.data = http->lowrecvbuf;
    http->soc.sndbuf.size = 1514;
    http->soc.sndbuf.data = http->lowsendbuf;
    CPS_SocRegister(&http->soc);
}

static CPSInAddr DWCi_Http_Resolve (DWCHttp * http)
{
    return CPS_Resolve(http->hostname);
}

/* Once the header is complete: counts the bytes of the body so far and reads Content-Length */
static BOOL DWCi_Http_CheckHeaderReceived (DWCHttp * http)
{
    DWCHttpBuffer * buf = &http->rep;
    char * text;
    char * label;
    char * value;
    char * end;
    char saved;

    text = buf->buffer;
    if (strstr(text, "\r\n\r\n") == NULL) {
        return FALSE;
    }
    text = strstr(text, "\r\n\r\n") + 4;
    OS_LockMutex(&http->content_len_mutex);
    http->receivedbody_len = buf->write_index - text;
    OS_UnlockMutex(&http->content_len_mutex);
    label = strstr(buf->buffer, "Content-Length: ");
    if (label == NULL) {
        return TRUE;
    }
    value = label + strlen("Content-Length: ");
    end = strstr(value, "\r\n");
    saved = *end;
    *end = 0;
    OS_LockMutex(&http->content_len_mutex);
    http->content_len = atol(value);
    OS_UnlockMutex(&http->content_len_mutex);
    *end = saved;
    return TRUE;
}

static void DWCi_Http_Thread (void * arg)
{
    DWCHttp * http = arg;
    int size;
    int room;
    char * request;
    u8 * data;
    int timeout;
    u32 length;
    CPSSoc * soc;
    CPSSslConnection * con;
    CPSInAddr ip;
    DWCHttpBuffer * buf;
    OSTick last;
    BOOL headerReceived;

    soc = &http->soc;
    con = &http->con;
    buf = &http->rep;
    headerReceived = FALSE;
    if (http->param.timeout > 0) {
        timeout = http->param.timeout;
    } else {
        timeout = 60000;
    }
    DWCi_Http_InitCpsSocket(http);
    ip = DWCi_Http_Resolve(http);
    if (ip == 0) {
        http->error = DWCHTTP_E_DNSERR;
        return;
    }
    CPS_SocUse();
    if (http->ssl_enabled == TRUE) {
        MI_CpuClear8(con, sizeof(CPSSslConnection));
        con->auth_callback = DWCi_Http_CPSCallback;
        con->server_name = http->hostname;
        soc->con = con;
        CPS_SetRootCa(DWCi_NasRootCerts, 11);
        CPS_SetSsl(TRUE);
    }
    CPS_SocBind(0, http->port, ip);
    if (CPS_TcpConnect() != 0) {
        http->error = DWCHTTP_E_CONERR;
        CPS_SocRelease();
        CPS_SocUnRegister();
        return;
    }
    request = http->req.buffer;
    length = CPS_SocWrite((u8 *)request, strlen(request));
    if ((s32)length <= 0) {
        http->error = DWCHTTP_E_SENDERR;
        goto cleanup;
    }
    CPS_SocFlush();
    if (!DWCi_Http_Yield(http)) {
        http->error = DWCHTTP_E_ABORT;
        goto cleanup;
    }
    buf->write_index = buf->buffer;
    buf->buffer_tail = buf->buffer + buf->length;
    last = OS_GetTick();
    for (;;) {
        if (CPSMyIp == 0) {
            http->error = DWCHTTP_E_SENDERR;
            goto cleanup;
        }
        length = CPS_SocGetLength();
        if ((s32)length < 0) {
            break;
        }
        if ((s32)length > 0) {
            last = OS_GetTick();
            data = CPS_SocRead(&length);
            if (data == NULL) {
                break;
            }
            room = buf->buffer_tail - 1 - buf->write_index;
            size = (int)length < room ? length : room;
            MI_CpuCopy8(data, buf->write_index, size);
            buf->write_index += size;
            *buf->write_index = 0;
            if (headerReceived == TRUE) {
                OS_LockMutex(&http->content_len_mutex);
                http->receivedbody_len += size;
                OS_UnlockMutex(&http->content_len_mutex);
            } else {
                headerReceived = DWCi_Http_CheckHeaderReceived(http);
            }
            if (length > size) {
                CPS_SocConsume(length);
                break;
            }
            CPS_SocConsume(size);
        }
        if (http->content_len >= 0 && http->receivedbody_len >= http->content_len) {
            break;
        }
        if (OS_TicksToMilliSeconds(OS_GetTick() - last) > timeout) {
            http->error = DWCHTTP_E_RECVTOUT;
            goto cleanup;
        }
        if (!DWCi_Http_Yield(http)) {
            http->error = DWCHTTP_E_ABORT;
            goto cleanup;
        }
    }
    CPS_TcpShutdown();
    CPS_TcpClose();
    CPS_SocRelease();
    CPS_SocUnRegister();
    http->error = DWCHTTP_E_FINISH;
    return;

cleanup:
    CPS_TcpShutdown();
    CPS_TcpClose();
    CPS_SocRelease();
    CPS_SocUnRegister();
}

void DWC_Http_Destroy (DWCHttp * http)
{
    DWCAuthFree free = http->param.free;

    if (http == NULL) {
        return;
    }
    DWCi_Http_DestroyResult(http, http->labelvalue, DWCHTTP_MAX_LABELVALUE);
    DWCi_Http_FreeBuffer(http, &http->rep);
    DWCi_Http_FreeBuffer(http, &http->req);
    if (http->lowrecvbuf != NULL) {
        free((unsigned long)"FREE http->lowrecvbuf", http->lowrecvbuf, 0);
        http->lowrecvbuf = NULL;
    }
    if (http->lowsendbuf != NULL) {
        free((unsigned long)"FREE http->lowsendbuf", http->lowsendbuf, 0);
        http->lowsendbuf = NULL;
    }
    MI_CpuClear8(http, sizeof(DWCHttp));
}

static DWCHttpError DWCi_Http_WriteBasicHeader (DWCHttp * http)
{
    DWCHttpBuffer * buf = &http->req;
    const char * format;
    int host, len, path;

    if (http->param.action == DWCHTTP_POST) {
        format = "POST /%s HTTP/1.0\r\nContent-type: application/x-www-form-urlencoded\r\nHost: %s\r\n\r\n";
    } else {
        format = "GET /%s HTTP/1.0\r\nHost: %s\r\n\r\n";
    }
    host = strlen(http->hostname);
    len = strlen(format);
    path = strlen(http->filepath);
    host += len - 4 + path;
    if (DWCi_Http_AllocBuffer(http, &http->req, host + 0x400) != TRUE) {
        return DWCHTTP_E_MEMERR;
    }
    buf->write_index += OS_SNPrintf(buf->write_index, buf->length, format, http->filepath, http->hostname);
    return DWCHTTP_E_NOERR;
}

/* Puts the line in front of the empty line that ends the header */
DWCHttpError DWC_Http_Add_HeaderItem (DWCHttp * http, char * label, char * data)
{
    DWCHttpBuffer * buf = &http->req;
    int len, format, room;
    char saved;
    char * line;
    int written;

    len = strlen(data);
    format = strlen("%s: %s\r\n");
    len = len + ((format - 4) + (int)strlen(label));
    room = buf->buffer_tail - buf->write_index;
    if (len + 1 > room) {
        if (!DWCi_Http_ReallocBuffer(http, buf, len - room + 1)) {
            return DWCHTTP_E_MEMERR;
        }
    }
    line = strstr(buf->buffer, "\r\n\r\n") + 2;
    saved = *line;
    memmove(line + len, line, strlen(line) + 1);
    written = OS_SNPrintf(line, len + 1, "%s: %s\r\n", label, data);
    line[written] = saved;
    buf->write_index += len;
    return DWCHTTP_E_NOERR;
}

DWCHttpError DWC_Http_Add_PostBase64Item (DWCHttp * http, const char * label, const char * data, unsigned long data_len)
{
    int encoded, formatLen, labelLen, total, room;
    DWCHttpBuffer * buf = &http->req;
    const char * format = http->num_postitem == 0 ? "%s=" : "&%s=";

    http->num_postitem++;
    encoded = DWC_Auth_Base64Encode(data, data_len, NULL, 0);
    formatLen = strlen(format);
    labelLen = strlen(label);
    total = (formatLen - 2) + labelLen + encoded;
    room = buf->buffer_tail - buf->write_index;
    if (total > room) {
        if (!DWCi_Http_ReallocBuffer(http, buf, total - room + 1)) {
            return DWCHTTP_E_MEMERR;
        }
        room = buf->buffer_tail - buf->write_index;
    }
    buf->write_index += OS_SNPrintf(buf->write_index, room, format, label);
    if (DWC_Auth_Base64Encode(data, data_len, buf->write_index, buf->buffer_tail - buf->write_index - 1) < 0) {
        return DWCHTTP_E_MEMERR;
    }
    buf->write_index += encoded;
    *buf->write_index = 0;
    return DWCHTTP_E_NOERR;
}

DWCHttpError DWC_Http_Add_Body (DWCHttp * http, const char * data)
{
    int len;
    DWCHttpBuffer * buf = &http->req;
    int room, written;

    len = strlen(data);
    room = buf->buffer_tail - buf->write_index;
    if (len > room) {
        if (!DWCi_Http_ReallocBuffer(http, buf, len - room + 1)) {
            return DWCHTTP_E_MEMERR;
        }
        room = buf->buffer_tail - buf->write_index;
    }
    written = OS_SNPrintf(buf->write_index, room, "%s", data);
    if (written != len) {
        return DWCHTTP_E_MEMERR;
    }
    buf->write_index += written;
    return DWCHTTP_E_NOERR;
}

/* Lets a certificate pass that is only out of date */
static int DWCi_Http_CPSCallback (int result, CPSSslConnection * con, int level)
{
    if (result & CPS_CERT_OUTOFDATE) {
        result &= ~CPS_CERT_OUTOFDATE;
    }
    return result;
}

static BOOL DWCi_Http_AllocBuffer (DWCHttp * http, DWCHttpBuffer * buf, u32 size)
{
    DWCAuthAlloc alloc = http->param.alloc;

    if (size == 0) {
        return FALSE;
    }
    buf->buffer = alloc((unsigned long)"ALLOC buf->buffer", size);
    if (buf->buffer == NULL) {
        return FALSE;
    }
    buf->write_index = buf->buffer;
    buf->length = size;
    buf->buffer_tail = buf->buffer + buf->length;
    return TRUE;
}

static void DWCi_Http_FreeBuffer (DWCHttp * http, DWCHttpBuffer * buf)
{
    DWCAuthFree free = http->param.free;

    if (buf->buffer) {
        free((unsigned long)"FREE buf->buffer", buf->buffer, 0);
    }
    MI_CpuClear8(buf, sizeof(DWCHttpBuffer));
}

static BOOL DWCi_Http_ReallocBuffer (DWCHttp * http, DWCHttpBuffer * buf, int grow)
{
    DWCAuthFree free = http->param.free;
    DWCAuthAlloc alloc = http->param.alloc;
    char * newptr;

    if (grow <= 0) {
        return FALSE;
    }
    newptr = alloc((unsigned long)"ALLOC newptr", buf->length + grow);
    if (!newptr) {
        return FALSE;
    }
    MI_CpuCopy8(buf->buffer, newptr, buf->length);
    free((unsigned long)"FREE buf->buffer", buf->buffer, 0);
    if (!newptr) {
        return FALSE;
    }
    buf->write_index = buf->write_index + (newptr - buf->buffer);
    buf->length += grow;
    buf->buffer = newptr;
    buf->buffer_tail = newptr + buf->length;
    return TRUE;
}

/* Takes the address apart: "http://" or "https://", host, ":port" (may be missing), "/path" */
static BOOL DWCi_Http_SetHostinfo (DWCHttp * http, const char * url)
{
    char * port = NULL, * p;

    if (strlen(url) >= DWCHTTP_MAXURL) {
        return FALSE;
    }
    strncpy(http->url, url, DWCHTTP_MAXURL);
    if (strlen(url) != strlen(http->url)) {
        return FALSE;
    }
    if (strstr(http->url, "http://")) {
        http->hostname = http->url + 7;
        http->ssl_enabled = FALSE;
        http->port = 80;
    } else {
        p = strstr(http->url, "https://");
        if (!p) {
            return FALSE;
        }
        http->hostname = p + 8;
        http->ssl_enabled = TRUE;
        http->port = 443;
    }
    p = strstr(http->hostname, ":");
    if (p) {
        *p = 0;
        port = p + 1;
    }
    p = strstr(http->hostname, "/");
    if (!p) {
        http->filepath = NULL;
    } else {
        *p = 0;
        http->filepath = p + 1;
    }
    if (port) {
        http->port = atol(port);
    }
    return TRUE;
}

static BOOL DWCi_Http_AddResult (DWCHttp * http, DWCHttpParseResult * result, const char * label, const char * value)
{
    DWCAuthAlloc alloc = http->param.alloc;
    DWCAuthFree free = http->param.free;

    if (result->index > result->len) {
        return FALSE;
    }
    result->entry[result->index].label = alloc((unsigned long)"ALLOC result->entry[i].label", strlen(label) + 1);
    if (result->entry[result->index].label) {
        result->entry[result->index].value = alloc((unsigned long)"ALLOC result->entry[i].value", strlen(value) + 1);
        if (result->entry[result->index].value) {
            strcpy(result->entry[result->index].label, label);
            strcpy(result->entry[result->index].value, value);
            result->index++;
            return TRUE;
        }
    }
    if (result->entry[result->index].label) {
        free((unsigned long)"FREE result->entry[i].label", result->entry[result->index].label, 0);
        result->entry[result->index].label = NULL;
    }
    if (result->entry[result->index].value) {
        free((unsigned long)"FREE result->entry[i].value", result->entry[result->index].value, 0);
        result->entry[result->index].value = NULL;
    }
    return FALSE;
}

/* Takes the answer apart: the status as "httpresult", then (only for 200, and if noparsebody is not TRUE) the lines "label: value"
 * of the header and the fields "label=value&..." of the body */
BOOL DWC_Http_ParseResult (DWCHttp * http, BOOL noparsebody)
{
    char * end;
    char * header_end;
    char savedLabel;
    DWCHttpParseResult result;
    char savedValue;
    int ret;
    char * text;
    char * colon;
    char * data;
    char * equals;
    char * line;
    char * body_end;
    char * status;
    char savedStatus;

    result.entry = http->labelvalue;
    result.len = DWCHTTP_MAX_LABELVALUE;
    result.index = 0;
    MI_CpuClear8(http->labelvalue, sizeof(http->labelvalue));
    text = http->rep.buffer;
    header_end = strstr(text, "\r\n\r\n");
    if (header_end == NULL) {
        return FALSE;
    }
    body_end = header_end + 4 + strlen(header_end + 4);
    data = strstr(text, " ");
    if (data == NULL) {
        return FALSE;
    }
    status = data + 1;
    savedStatus = status[3];
    status[3] = 0;
    ret = DWCi_Http_AddResult(http, &result, "httpresult", status);
    if (ret != TRUE) {
        status[3] = savedStatus;
        return FALSE;
    }
    status[3] = savedStatus;
    if (noparsebody == TRUE || strncmp(status, "200", 3) != 0) {
        return TRUE;
    }
    line = strstr(status + 4, "\r\n");
    if (line == NULL) {
        return FALSE;
    }
    line += 2;
    while (line[0] != '\r' && line[1] != '\n') {
        colon = strstr(line, ": ");
        if (colon == NULL) {
            break;
        }
        savedLabel = *colon;
        *colon = 0;
        data = colon + 2;
        end = strstr(data, "\r\n");
        if (end == NULL) {
            *colon = savedLabel;
            break;
        }
        savedValue = *end;
        *end = 0;
        if (DWCi_Http_AddResult(http, &result, line, data) != TRUE) {
            *colon = savedLabel;
            *end = savedValue;
            return FALSE;
        }
        line = data + strlen(data);
        *colon = savedLabel;
        *end = savedValue;
        line += 2;
    }
    line = header_end + 4;
    if (line < body_end) {
        do {
            equals = strstr(line, "=");
            if (equals == NULL) {
                break;
            }
            savedLabel = *equals;
            *equals = 0;
            text = equals + 1;
            end = strstr(text, "&");
            if (end == NULL) {
                end = strstr(text, "\r\n");
            }
            if (end != NULL) {
                savedValue = *end;
                *end = 0;
            }
            if (DWCi_Http_AddResult(http, &result, line, text) != TRUE) {
                *equals = savedLabel;
                if (end != NULL) {
                    *end = savedValue;
                }
                return FALSE;
            }
            line = text + strlen(text);
            *equals = savedLabel;
            line++;
            if (end != NULL) {
                *end = savedValue;
            }
        } while (line < body_end);
    }
    return TRUE;
}

char * DWC_Http_GetResult (DWCHttp * http, char * label)
{
    int i;

    for (i = 0; i < DWCHTTP_MAX_LABELVALUE; i++) {
        if (http->labelvalue[i].label == NULL) {
            break;
        }
        if (strcmp(label, http->labelvalue[i].label) == 0) {
            return http->labelvalue[i].value;
        }
    }
    return NULL;
}

int DWC_Http_GetBase64DecodedResult (DWCHttp * http, char * label, char * buffer, unsigned long buffer_len)
{
    char * value = DWC_Http_GetResult(http, label);
    u32 len;

    if (!value) {
        return 0;
    }
    len = DWC_Auth_Base64Decode(value, strlen(value), buffer, buffer_len);
    if (len == -1 || len >= buffer_len) {
        return len;
    }
    buffer[len] = 0;
    return len;
}

BOOL DWC_Http_GetRawResult (DWCHttp * http, char * label, char * buffer, int buffer_len)
{
    char * value = DWC_Http_GetResult(http, label);

    if (!value) {
        return FALSE;
    }
    if ((int)strlen(value) >= buffer_len) {
        return FALSE;
    }
    strcpy(buffer, value);
    return TRUE;
}

static void DWCi_Http_DestroyResult (DWCHttp * http, DWCHttpLabelValue * array_entry, int len)
{
    DWCAuthFree free = http->param.free;
    int i;

    for (i = 0; i < len; i++) {
        if (array_entry[i].label) {
            free((unsigned long)"FREE array_entry[i].label", array_entry[i].label, 0);
            array_entry[i].label = NULL;
        }
        if (array_entry[i].value) {
            free((unsigned long)"FREE array_entry[i].value", array_entry[i].value, 0);
            array_entry[i].value = NULL;
        }
    }
}
