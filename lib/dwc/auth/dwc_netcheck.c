/* dwc_netcheck of the DWC library (NitroDWC): test of the connection, in a thread: reaches the test server, logs in at the
 * authentication server when the console has no Wi-Fi ID yet, and answers the login page of a hotspot through that server.
 * Our own C, except 02099F88, 0209AF60, 0209AFEC, 0209B004 (public code of hgss, lib/NitroDWC/src/auth_netcheck.c). Types and public
 * functions from the headers of ntrtwl (auth/dwc_netcheck.h); DWCishotspot and the private functions after pokebw2,
 * lib/dwc/src/auth/dwc_conntest.c; DWCnetcheck, DWChttp and the members body_302 and body_wayport after the texts that the
 * ROM passes to alloc and free. These texts are cast because the public type of alloc and free (auth/util_alloc.h) takes the name as
 * unsigned long; the order of the texts in the ROM (those inside the loop of the thread first) comes out only that way. */
#include <nitro.h>
#include <stdlib.h>
#include <string.h>
#include <auth/dwc_auth.h>
#include <auth/dwc_netcheck.h>
#include <auth/dwc_cal.h>

typedef struct {
    u8 stack[0x1000];
    DWCNetcheckError error;
    int returncode;
    u8 http_labelvalue[0x100];
    DWCNetcheckParam param;
    char * body_302;
    char * body_wayport;
    OSThread thread;
    OSMutex mutex;
} DWCNetcheck;

static void DWCi_Netcheck_StartThread(void);
static void DWCi_Netcheck_Thread(void * arg);
static void DWCi_Netcheck_SetError(DWCNetcheckError error);

extern DWCHttpParam DWCauthhttpparam;

/* the headers of ntrtwl have no errno.h */
extern int errno;
#define ERANGE 34

static const char * DWCi_ConnTestUrl = "http://conntest.nintendowifi.net/";

/* This order of definition gives the .bss of three versions of the library through the compiler's size sort: ACWW (overlay 65: DWChttp
 * 0229061C, DWCnetcheck 02290620, it has no others), Dawn and pokediamond (overlay 4, 02210484 to 02210490), and hgss (0221A6B8 to
 * 0221A6CC, there with the address of the server in front). */
BOOL DWCishotspot;
/* Not in the ROM: nothing there reads it and the linker leaves it out. hgss keeps the word (0221A6C8), nothing reads it there either;
 * name and type after pokebw2. Its place decides the order of the others. */
int DWCi_ConnTestUnk08;
DWCHttp * DWChttp;
DWCNetcheck * DWCnetcheck;
BOOL DWCi_ConnTestAllow302; /* nothing in the ROM sets it */
DWCHttpParam DWCi_ConnTestConfig;
DWCAuthParam DWCi_ConnTestInit;

DWCNetcheckError DWC_Netcheck_Create (DWCNetcheckParam * param)
{
    DWCAuthAlloc alloc = param->alloc;

    if (DWCnetcheck) {
        return DWCNETCHECK_E_MEMERR;
    }
    DWCnetcheck = alloc((unsigned long)"ALLOC DWCnetcheck", sizeof(DWCNetcheck));
    if (!DWCnetcheck) {
        return DWCNETCHECK_E_MEMERR;
    }
    MI_CpuClear8(DWCnetcheck, sizeof(DWCNetcheck));
    DWCnetcheck->returncode = -99999;
    DWCnetcheck->param = *param;
    if (DWChttp) {
        return DWCNETCHECK_E_MEMERR;
    }
    DWChttp = alloc((unsigned long)"ALLOC DWChttp", sizeof(DWCHttp));
    if (!DWChttp) {
        return DWCNETCHECK_E_MEMERR;
    }
    DWCishotspot = FALSE;
    OS_InitMutex(&DWCnetcheck->mutex);
    DWCi_Netcheck_StartThread();
    return DWCNETCHECK_E_NOERR;
}

/* Bug of the library: param is read before the test for NULL */
void DWC_Netcheck_Destroy (void)
{
    DWCAuthFree free = DWCnetcheck->param.free;

    if (DWChttp) {
        DWC_Http_Destroy(DWChttp);
        free((unsigned long)"FREE DWChttp", DWChttp, 0);
        DWChttp = NULL;
    }
    DWC_Auth_Destroy();
    if (!DWCnetcheck) {
        return;
    }
    if (DWCnetcheck->body_302) {
        free((unsigned long)"FREE DWCnetcheck->body_302", DWCnetcheck->body_302, 0);
        DWCnetcheck->body_302 = NULL;
    }
    if (DWCnetcheck->body_wayport) {
        free((unsigned long)"FREE DWCnetcheck->body_wayport", DWCnetcheck->body_wayport, 0);
        DWCnetcheck->body_wayport = NULL;
    }
    free((unsigned long)"FREE DWCnetcheck", DWCnetcheck, 0);
    DWCnetcheck = NULL;
}

void DWC_Netcheck_Abort (void)
{
    if (!DWCnetcheck) {
        return;
    }
    if (DWChttp) {
        DWC_Http_Abort(DWChttp);
    }
    DWC_Auth_Abort();
    if (DWCnetcheck->thread.id) {
        OS_JoinThread(&DWCnetcheck->thread);
    }
    DWCnetcheck->returncode = -7;
}

DWCNetcheckError DWC_Netcheck_GetError (void)
{
    DWCNetcheckError error;

    OS_LockMutex(&DWCnetcheck->mutex);
    error = DWCnetcheck->error;
    OS_UnlockMutex(&DWCnetcheck->mutex);
    return error;
}

int DWC_Netcheck_GetReturnCode (void)
{
    return DWCnetcheck->returncode;
}

static void DWCi_Netcheck_StartThread (void)
{
    if (DWCnetcheck->thread.id && !OS_IsThreadTerminated(&DWCnetcheck->thread)) {
        return;
    }
    OS_CreateThread(&DWCnetcheck->thread, DWCi_Netcheck_Thread, DWCnetcheck, DWCnetcheck->stack + sizeof(DWCnetcheck->stack), sizeof(DWCnetcheck->stack), 16);
    OS_WakeupThreadDirect(&DWCnetcheck->thread);
}

static void DWCi_Netcheck_Thread (void * arg)
{
    char * response;
    int httpresult;
    char returncd[4];
    DWCWiFiInfo wifiinfo;
    DWCAuthResult result;
    DWCCalInfo info;
    DWCAuthAlloc alloc = DWCnetcheck->param.alloc;
    DWCAuthFree free = DWCnetcheck->param.free;
    char * url = NULL;
    char * data = NULL;
    int url_len, data_len, wait_len;
    char * wait = NULL;
    int n;
    int msec;
    char * copy;
    char * body;

    while (TRUE) {
        DWCi_ConnTestConfig.url = DWCi_ConnTestUrl;
        DWCi_ConnTestConfig.action = DWCHTTP_GET;
        DWCi_ConnTestConfig.len_recvbuf = 0x1000;
        DWCi_ConnTestConfig.alloc = alloc;
        DWCi_ConnTestConfig.free = free;
        DWCi_ConnTestConfig.timeout = 20000;
        DWCnetcheck->returncode = -2;
        if (DWC_Http_Create(DWChttp, &DWCi_ConnTestConfig)) {
            DWC_Http_Destroy(DWChttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPINITERR);
            goto done;
        }
        if (DWC_Http_FinishHeader(DWChttp)) {
            DWC_Http_Destroy(DWChttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPINITERR);
            goto done;
        }
        DWC_Http_StartThread(DWChttp, OS_GetThreadPriority(OS_GetCurrentThread()) - 1);
        if (DWChttp->thread.id != 0) {
            OS_JoinThread(&DWChttp->thread);
        }
        switch (DWChttp->error) {
        case DWCHTTP_E_DNSERR:
            DWCnetcheck->returncode = -1;
        default:
            DWC_Http_Destroy(DWChttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPERR);
            goto done;
        case DWCHTTP_E_FINISH:
            break;
        }
        if (DWC_Http_ParseResult(DWChttp, FALSE) != TRUE) {
            DWC_Http_Destroy(DWChttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPPARSEERR);
            goto done;
        }
        httpresult = atol(DWC_Http_GetResult(DWChttp, "httpresult"));
        if (errno == ERANGE) {
            DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPPARSEERR);
            goto done;
        }
        switch (httpresult) {
        case 200:
            break;
        case 302:
            DWCishotspot = TRUE;
            if (DWCnetcheck->body_wayport != NULL) {
                /* sent to the login page again, after the login: tell the server what the hotspot answered */
                DWCnetcheck->returncode = -6;
                DWC_Http_Destroy(DWChttp);
                DWCi_ConnTestConfig.url = DWCauthhttpparam.url;
                DWCi_ConnTestConfig.action = DWCHTTP_POST;
                DWCi_ConnTestConfig.len_recvbuf = 0x200;
                DWCi_ConnTestConfig.alloc = alloc;
                DWCi_ConnTestConfig.free = free;
                DWCi_ConnTestConfig.timeout = 20000;
                if (strcmp(DWCi_ConnTestConfig.url, "https://nas.nintendowifi.net/ac") != 0) {
                    DWCi_ConnTestConfig.ignoreca = TRUE;
                }
                if (DWC_Http_Create(DWChttp, &DWCi_ConnTestConfig)) {
                    DWC_Http_Destroy(DWChttp);
                    DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPINITERR);
                    goto done;
                }
                if (!DWC_Auth_GetCalInfoFromNVRAM(&info) || !DWC_Auth_SetCalInfoToHttp(DWChttp, &info, TRUE)) {
                    DWC_Http_Destroy(DWChttp);
                    DWCi_Netcheck_SetError(DWCNETCHECK_E_CANTADDPOSTITEM);
                    goto done;
                }
                if (DWC_Http_Add_PostBase64Item(DWChttp, "action", "message", 7)
                    || (body = DWCnetcheck->body_wayport, DWC_Http_Add_PostBase64Item(DWChttp, "HotSpotResponse", body, strlen(body)))) {
                    DWC_Http_Destroy(DWChttp);
                    DWCi_Netcheck_SetError(DWCNETCHECK_E_CANTADDPOSTITEM);
                    goto done;
                }
                free((unsigned long)"FREE DWCnetcheck->body_wayport", DWCnetcheck->body_wayport, 0);
                DWCnetcheck->body_wayport = NULL;
                if (DWC_Http_FinishHeader(DWChttp)) {
                    DWC_Http_Destroy(DWChttp);
                    DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPINITERR);
                    goto done;
                }
                DWC_Http_StartThread(DWChttp, OS_GetThreadPriority(OS_GetCurrentThread()) - 1);
                if (DWChttp->thread.id != 0) {
                    OS_JoinThread(&DWChttp->thread);
                }
                switch (DWChttp->error) {
                case DWCHTTP_E_DNSERR:
                    DWCnetcheck->returncode = -1;
                default:
                    DWC_Http_Destroy(DWChttp);
                    DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPERR);
                    goto done;
                case DWCHTTP_E_FINISH:
                    DWC_Http_Destroy(DWChttp);
                    DWCi_Netcheck_SetError(DWCNETCHECK_E_302TWICE);
                    goto done;
                }
            } else {
                response = DWChttp->rep.buffer;
                if (response == NULL) {
                    DWC_Http_Destroy(DWChttp);
                    DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPPARSEERR);
                    goto done;
                }
                DWCnetcheck->body_302 = alloc((unsigned long)"ALLOC DWCnetcheck->body_302", strlen(response) + 1);
                copy = DWCnetcheck->body_302;
                if (copy == NULL) {
                    DWC_Http_Destroy(DWChttp);
                    DWCi_Netcheck_SetError(DWCNETCHECK_E_MEMERR);
                    goto done;
                }
                strncpy(copy, response, strlen(response));
            }
            break;
        default:
            DWC_Http_Destroy(DWChttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_NETUNAVAIL);
            goto done;
        }
        DWC_Http_Destroy(DWChttp);
        DWCi_BM_GetWiFiInfo(&wifiinfo);
        if (wifiinfo.attestedUserId == 0) {
            DWCnetcheck->returncode = -3;
            DWCi_ConnTestInit.ingamesn[0] = 0;
            DWCi_ConnTestInit.gsbrcd[0] = 0;
            DWCi_ConnTestInit.alloc = DWCnetcheck->param.alloc;
            DWCi_ConnTestInit.free = DWCnetcheck->param.free;
            if (DWC_Auth_Create(&DWCi_ConnTestInit, DWChttp)) {
                DWCi_Netcheck_SetError(DWCNETCHECK_E_AUTHINITERR);
                goto done;
            }
            DWC_Auth_Join();
            if (DWC_Auth_GetError() != DWCAUTH_E_FINISH) {
                if (DWC_Auth_GetError() == DWCAUTH_E_DNSERR) {
                    DWCnetcheck->returncode = -1;
                } else {
                    DWC_Auth_GetResult(&result);
                    if (DWCi_ConnTestAllow302 == TRUE && (result.returncode == -23302 || DWC_Auth_GetError() == DWCAUTH_E_HTTPCONERR)) {
                        DWCnetcheck->returncode = 0;
                        DWC_Auth_Destroy();
                        DWCi_Netcheck_SetError(DWCNETCHECK_E_NETAVAIL);
                        goto done;
                    }
                    DWCnetcheck->returncode = result.returncode;
                }
                DWC_Auth_Destroy();
                DWCi_Netcheck_SetError(DWCNETCHECK_E_AUTHERR);
                goto done;
            }
            DWC_Auth_Destroy();
        }
        if (httpresult == 200) {
            DWCnetcheck->returncode = 0;
            DWCi_Netcheck_SetError(DWCNETCHECK_E_NETAVAIL);
            goto done;
        }

        /* the server takes the login page of the hotspot apart */
        DWCnetcheck->returncode = -4;
        DWCi_ConnTestConfig.url = DWCauthhttpparam.url;
        DWCi_ConnTestConfig.action = DWCHTTP_POST;
        DWCi_ConnTestConfig.len_recvbuf = 0x1000;
        DWCi_ConnTestConfig.alloc = alloc;
        DWCi_ConnTestConfig.free = free;
        DWCi_ConnTestConfig.timeout = 40000;
        if (strcmp(DWCi_ConnTestConfig.url, "https://nas.nintendowifi.net/ac") != 0) {
            DWCi_ConnTestConfig.ignoreca = TRUE;
        }
        if (DWC_Http_Create(DWChttp, &DWCi_ConnTestConfig)) {
            DWC_Http_Destroy(DWChttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPINITERR);
            goto done;
        }
        if (!DWC_Auth_GetCalInfoFromNVRAM(&info) || !DWC_Auth_SetCalInfoToHttp(DWChttp, &info, TRUE)) {
            DWC_Http_Destroy(DWChttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_CANTADDPOSTITEM);
            goto done;
        }
        if (DWC_Http_Add_PostBase64Item(DWChttp, "action", "parse", 5)
            || (body = DWCnetcheck->body_302, DWC_Http_Add_PostBase64Item(DWChttp, "HTML", body, strlen(body)))) {
            DWC_Http_Destroy(DWChttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_CANTADDPOSTITEM);
            goto done;
        }
        free((unsigned long)"FREE DWCnetcheck->body_302", DWCnetcheck->body_302, 0);
        DWCnetcheck->body_302 = NULL;
        if (DWC_Http_FinishHeader(DWChttp)) {
            DWC_Http_Destroy(DWChttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPINITERR);
            goto done;
        }
        DWC_Http_StartThread(DWChttp, OS_GetThreadPriority(OS_GetCurrentThread()) - 1);
        if (DWChttp->thread.id != 0) {
            OS_JoinThread(&DWChttp->thread);
        }
        switch (DWChttp->error) {
        case DWCHTTP_E_CONERR:
            DWC_Http_Destroy(DWChttp);
            if (DWCi_ConnTestAllow302 == TRUE) {
                DWCnetcheck->returncode = 0;
                DWCi_Netcheck_SetError(DWCNETCHECK_E_NETAVAIL);
            } else {
                DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPERR);
            }
            goto done;
        case DWCHTTP_E_DNSERR:
            DWCnetcheck->returncode = -1;
        default:
            DWC_Http_Destroy(DWChttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPERR);
            goto done;
        case DWCHTTP_E_FINISH:
            break;
        }
        if (DWC_Http_ParseResult(DWChttp, FALSE) != TRUE) {
            DWC_Http_Destroy(DWChttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPPARSEERR);
            goto done;
        }
        httpresult = atol(DWC_Http_GetResult(DWChttp, "httpresult"));
        if (errno == ERANGE) {
            DWC_Http_Destroy(DWChttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPPARSEERR);
            goto done;
        }
        if (httpresult != 200) {
            DWC_Http_Destroy(DWChttp);
            if (DWCi_ConnTestAllow302 == TRUE && httpresult == 302) {
                DWCnetcheck->returncode = 0;
                DWCi_Netcheck_SetError(DWCNETCHECK_E_NETAVAIL);
            } else {
                DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPPARSEERR);
            }
            goto done;
        }
        if (DWC_Http_GetBase64DecodedResult(DWChttp, "returncd", returncd, sizeof(returncd)) <= 0) {
            DWC_Http_Destroy(DWChttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_NASPARSEERR);
            goto done;
        }
        n = atol(returncd);
        if (errno == ERANGE) {
            DWC_Http_Destroy(DWChttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_NASPARSEERR);
            goto done;
        }
        if (DWCi_ConnTestAllow302 == TRUE && n == 114) {
            DWCnetcheck->returncode = 0;
            DWCi_Netcheck_SetError(DWCNETCHECK_E_NETAVAIL);
            goto done;
        }
        if (n >= 100) {
            DWC_Http_Destroy(DWChttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_AUTHERR);
            goto done;
        }
        url_len = DWC_Http_GetBase64DecodedResult(DWChttp, "url", NULL, 0);
        if (url_len <= 0) {
            DWC_Http_Destroy(DWChttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_NASPARSEERR);
            goto done;
        }
        data_len = DWC_Http_GetBase64DecodedResult(DWChttp, "data", NULL, 0);
        if (data_len <= 0) {
            DWC_Http_Destroy(DWChttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_NASPARSEERR);
            goto done;
        }
        wait_len = DWC_Http_GetBase64DecodedResult(DWChttp, "wait", NULL, 0);
        url = alloc((unsigned long)"ALLOC url", url_len + 1);
        if (url == NULL) {
            DWC_Http_Destroy(DWChttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_MEMERR);
            goto done;
        }
        data = alloc((unsigned long)"ALLOC data_len", data_len + 1);
        if (data == NULL) {
            DWC_Http_Destroy(DWChttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_MEMERR);
            goto done;
        }
        if (wait_len > 0) {
            wait = alloc((unsigned long)"ALLOC wait_len", wait_len + 1);
            if (wait == NULL) {
                DWC_Http_Destroy(DWChttp);
                DWCi_Netcheck_SetError(DWCNETCHECK_E_MEMERR);
                goto done;
            }
        }
        n = DWC_Http_GetBase64DecodedResult(DWChttp, "url", url, url_len + 1);
        if (n < 0) {
            DWC_Http_Destroy(DWChttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_NASPARSEERR);
            goto done;
        }
        url[n] = 0;
        n = DWC_Http_GetBase64DecodedResult(DWChttp, "data", data, data_len + 1);
        if (n < 0) {
            DWC_Http_Destroy(DWChttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_NASPARSEERR);
            goto done;
        }
        data[n] = 0;
        msec = 0;
        if (wait_len > 0) {
            n = DWC_Http_GetBase64DecodedResult(DWChttp, "wait", wait, wait_len + 1);
            if (n < 0) {
                DWC_Http_Destroy(DWChttp);
                DWCi_Netcheck_SetError(DWCNETCHECK_E_NASPARSEERR);
                goto done;
            }
            wait[n] = 0;
            n = atol(wait);
            if (errno == ERANGE) {
                DWC_Http_Destroy(DWChttp);
                DWCi_Netcheck_SetError(DWCNETCHECK_E_NASPARSEERR);
                goto done;
            }
            msec = n * 1000;
            if (msec > 180000) {
                msec = 180000;
            }
        }
        DWC_Http_Destroy(DWChttp);

        /* log in at the hotspot with what the server made of its page, then test again */
        DWCnetcheck->returncode = -5;
        DWCi_ConnTestConfig.url = url;
        DWCi_ConnTestConfig.action = DWCHTTP_POST;
        DWCi_ConnTestConfig.len_recvbuf = 0x1000;
        DWCi_ConnTestConfig.alloc = alloc;
        DWCi_ConnTestConfig.free = free;
        DWCi_ConnTestConfig.timeout = 120000;
        if (DWC_Http_Create(DWChttp, &DWCi_ConnTestConfig)) {
            DWC_Http_Destroy(DWChttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPINITERR);
            goto done;
        }
        if (DWC_Http_Add_Body(DWChttp, data)) {
            DWC_Http_Destroy(DWChttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_CANTADDPOSTITEM);
            goto done;
        }
        if (DWC_Http_FinishHeader(DWChttp)) {
            DWC_Http_Destroy(DWChttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPINITERR);
            goto done;
        }
        DWC_Http_StartThread(DWChttp, OS_GetThreadPriority(OS_GetCurrentThread()) - 1);
        if (DWChttp->thread.id != 0) {
            OS_JoinThread(&DWChttp->thread);
        }
        switch (DWChttp->error) {
        case DWCHTTP_E_DNSERR:
            DWCnetcheck->returncode = -1;
        default:
            DWC_Http_Destroy(DWChttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPERR);
            goto done;
        case DWCHTTP_E_FINISH:
            break;
        }
        if (DWC_Http_ParseResult(DWChttp, TRUE) != TRUE) {
            DWC_Http_Destroy(DWChttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPPARSEERR);
            goto done;
        }
        response = DWChttp->rep.buffer;
        if (response == NULL) {
            DWC_Http_Destroy(DWChttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_HTTPPARSEERR);
            goto done;
        }
        DWCnetcheck->body_wayport = alloc((unsigned long)"ALLOC DWCnetcheck->body_wayport", strlen(response) + 1);
        copy = DWCnetcheck->body_wayport;
        if (copy == NULL) {
            DWC_Http_Destroy(DWChttp);
            DWCi_Netcheck_SetError(DWCNETCHECK_E_MEMERR);
            goto done;
        }
        strncpy(copy, response, strlen(response));
        DWC_Http_Destroy(DWChttp);
        OS_Sleep(msec);
    }

done:
    if (url != NULL) {
        free((unsigned long)"FREE url", url, 0);
    }
    if (data != NULL) {
        free((unsigned long)"FREE data", data, 0);
    }
    if (wait != NULL) {
        free((unsigned long)"FREE wait", wait, 0);
    }
}

static void DWCi_Netcheck_SetError (DWCNetcheckError error)
{
    OS_LockMutex(&DWCnetcheck->mutex);
    DWCnetcheck->error = error;
    OS_UnlockMutex(&DWCnetcheck->mutex);
}
