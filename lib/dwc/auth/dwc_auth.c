/* dwc_auth of the DWC library (NitroDWC): login at the authentication server of the Nintendo Wi-Fi Connection, in a thread.
 * Our own C; types from the public headers (ntrtwl, auth/dwc_auth.h and auth/dwc_http.h), names of the private functions after
 * pokebw2, lib/dwc/src/auth/dwc_auth.c, which also gives the file its name and its first and last function.
 * The names passed to alloc and free are cast because their public type (auth/util_alloc.h) takes an unsigned long; the ROM passes texts. */
#include <nitro.h>
#include <stdlib.h>
#include <string.h>
#include <auth/dwc_auth.h>
#include <auth/dwc_netcheck.h>
#include <auth/dwc_cal.h>
#include <auth/dwc_nastime.h>
#include <bm/util_wifiidtool.h>

typedef struct {
    u8 stack[0x1000];
    int retry;
    DWCAuthError error;
    DWCAuthResult result;
    DWCAuthParam param;
    u8 http_labelvalue[0x100];
    DWCHttp * http;
    OSThread thread;
    OSMutex mutex;
    BOOL abort;
} DWCAuth;

static void DWCi_Auth_StartThread(void);
static DWCAuthError DWCi_Auth_Start(BOOL readWiFiInfo);
static void DWCi_Auth_Thread(void * arg);
static DWCAuthError DWCi_Auth_ParseHttp(void);
static DWCAuthError DWCi_Auth_FillResult(void);
static DWCAuthError DWCi_Auth_Prepare_FirstPost(DWCHttp * http, const char * gsbrcd, const u16 * ingamesn);
static void DWCi_Auth_SetError(DWCAuthError error);

extern BOOL DWCishotspot;

/* the headers of ntrtwl have no errno.h and no wchar.h */
extern int errno;
#define ERANGE 34
extern u32 wcslen(const u16 * s);

/* bm/util_wifiidtool.c, not in the header of ntrtwl */
extern BOOL DWCi_AUTH_UpDateWiFiID(DWCWiFiInfo * wifiinfo, void * work);
extern BOOL DWCi_AUTH_RemakeWiFiID(DWCWiFiInfo * wifiinfo);

/* The size sort of the compiler makes the order of the ROM from this order of definition: DWCauthiswfc 021F5008,
 * DWCauthingamesncheckresult 021F500C, DWCauth 021F5010, DWCauthwifiinfo 021F5014 (the same in pokediamond, overlay 4, 02210460 to
 * 0221046C). It is the order in which hgss has them (AuthState: state, mode, work, userId). */
DWCAuthIngamesnCheckResult DWCauthingamesncheckresult;
static BOOL DWCauthiswfc;
static DWCAuth * DWCauth;
static DWCWiFiInfo DWCauthwifiinfo;

DWCHttpParam DWCauthhttpparam = { "https://nas.test.nintendowifi.net/ac", DWCHTTP_POST, 0x1000, NULL, NULL, FALSE, 20000 };

void DWC_Auth_SetCustomNas (const char * nasaddr)
{
    DWCauthhttpparam.url = nasaddr;
}

DWCAuthError DWC_Auth_Create (DWCAuthParam * param, void * http)
{
    DWCAuth * work;
    DWCAuthAlloc alloc = param->alloc;

    if (DWCauth) {
        return DWCAUTH_E_MEMERR;
    }
    DWCauth = alloc((unsigned long)"ALLOC DWCauth", sizeof(DWCAuth));
    if (!DWCauth) {
        return DWCAUTH_E_MEMERR;
    }
    MI_CpuClear8(DWCauth, sizeof(DWCAuth));
    DWCauth->http = http;
    DWCauthingamesncheckresult = DWC_AUTH_INGAMESN_NOT_CHECKED;
    MI_CpuClear8(&DWCauth->result, sizeof(DWCAuthResult));
    DWCauth->result.returncode = 20100;
    work = DWCauth;
    work->param = *param;
    work->param.ingamesn[DWCAUTH_INGAMESN_LEN - 1] = 0;
    DWCauth->param.gsbrcd[DWCAUTH_GSBRCDBYTES - 1] = 0;
    DWCauth->error = DWCi_Auth_Start(TRUE);
    if (DWCauth->error) {
        return DWCauth->error;
    }
    DWCauthiswfc = FALSE;
    DWCi_Auth_StartThread();
    return DWCAUTH_E_NOERR;
}

static void DWCi_Auth_StartThread (void)
{
    OS_InitMutex(&DWCauth->mutex);
    DWCauth->abort = FALSE;
    if (DWCauth->thread.id && !OS_IsThreadTerminated(&DWCauth->thread)) {
        return;
    }
    OS_CreateThread(&DWCauth->thread, DWCi_Auth_Thread, &DWCauth, DWCauth->stack + sizeof(DWCauth->stack), sizeof(DWCauth->stack), 16);
    OS_WakeupThreadDirect(&DWCauth->thread);
}

void DWC_Auth_Abort (void)
{
    if (!DWCauth) {
        return;
    }
    OS_LockMutex(&DWCauth->mutex);
    DWCauth->abort = TRUE;
    OS_UnlockMutex(&DWCauth->mutex);
    if (DWCauth->http) {
        DWC_Http_Abort(DWCauth->http);
    }
    if (DWCauth->thread.id) {
        OS_JoinThread(&DWCauth->thread);
    }
}

void DWC_Auth_Destroy (void)
{
    DWCAuthFree free;

    if (!DWCauth) {
        return;
    }
    free = DWCauth->param.free;
    if (DWCauth->http) {
        DWC_Http_Destroy(DWCauth->http);
    }
    free((unsigned long)"FREE DWCauth", DWCauth, 0);
    DWCauth = NULL;
}

void DWC_Auth_Join (void)
{
    if (DWCauth->thread.id) {
        OS_JoinThread(&DWCauth->thread);
    }
}

DWCAuthError DWC_Auth_GetError (void)
{
    DWCAuthError error;

    if (!DWCauth) {
        return DWCAUTH_E_NOTINITIALIZED;
    }
    OS_LockMutex(&DWCauth->mutex);
    error = DWCauth->error;
    OS_UnlockMutex(&DWCauth->mutex);
    return error;
}

/* Bug of the library: without a login the result is copied from near address 0 after it was cleared */
void DWC_Auth_GetResult (DWCAuthResult * result)
{
    if (!DWCauth) {
        MI_CpuClear8(result, sizeof(DWCAuthResult));
    }
    MI_CpuCopy8(&DWCauth->result, result, sizeof(DWCAuthResult));
    if (result->returncode < 20000 || result->returncode >= 30000) {
        result->returncode = 20998;
    }
    if (result->returncode >= 20100) {
        result->returncode = -result->returncode;
    }
}

static DWCAuthError DWCi_Auth_Start (BOOL readWiFiInfo)
{
    if (strcmp(DWCauthhttpparam.url, "https://nas.nintendowifi.net/ac") != 0) {
        DWCauthhttpparam.ignoreca = TRUE;
    }
    DWCauthhttpparam.alloc = DWCauth->param.alloc;
    DWCauthhttpparam.free = DWCauth->param.free;
    if (DWC_Http_Create(DWCauth->http, &DWCauthhttpparam) != DWCHTTP_E_NOERR) {
        return DWCAUTH_E_HTTPINITERR;
    }
    if (readWiFiInfo == TRUE) {
        DWCi_BM_GetWiFiInfo(&DWCauthwifiinfo);
    }
    DWCauth->error = DWCi_Auth_Prepare_FirstPost(DWCauth->http, DWCauth->param.gsbrcd, DWCauth->param.ingamesn);
    if (DWCauth->error) {
        return DWCAUTH_E_HTTPINITERR;
    }
    if (DWC_Http_FinishHeader(DWCauth->http) != DWCHTTP_E_NOERR) {
        return DWCAUTH_E_HTTPINITERR;
    }
    DWC_Http_StartThread(DWCauth->http, OS_GetThreadPriority(OS_GetCurrentThread()) - 1);
    return DWCAUTH_E_NOERR;
}

/* Waits for the answer of the server, up to three tries */
static void DWCi_Auth_Thread (void * arg)
{
    int retry = 0;

    for (;;) {
        int readWiFiInfo, status;
        OSTick start;

        if (DWCauth->http->thread.id) {
            OS_JoinThread(&DWCauth->http->thread);
        }
        if (DWCauth->http->error != DWCHTTP_E_FINISH) {
            DWCauth->result.returncode = 20100;
            status = DWCauth->http->error;
            if (status == DWCHTTP_E_ABORT) {
                DWCi_Auth_SetError(DWCAUTH_E_ABORT);
                return;
            }
            if (retry > 2) {
                if (status == DWCHTTP_E_DNSERR) {
                    DWCi_Auth_SetError(DWCAUTH_E_DNSERR);
                    return;
                }
                if (status == DWCHTTP_E_CONERR) {
                    DWCi_Auth_SetError(DWCAUTH_E_HTTPCONERR);
                    return;
                }
                DWCi_Auth_SetError(DWCAUTH_E_HTTPERR);
                return;
            }
            readWiFiInfo = TRUE;
            retry++;
        } else {
            status = DWCi_Auth_ParseHttp();
            switch (status) {
            case DWCAUTH_E_FINISH:
                DWCi_Auth_SetError(DWCAUTH_E_FINISH);
                return;
            case DWCAUTH_E_NASALREADYEXIST:
                if (retry > 2) {
                    DWCi_Auth_SetError(DWCAUTH_E_NASALREADYEXIST);
                    return;
                }
                readWiFiInfo = FALSE;
                retry++;
                break;
            case DWCAUTH_E_NASACCTEXPIRE:
                DWCi_Auth_SetError(status);
                return;
            default:
                if (retry >= 2) {
                    DWCi_Auth_SetError(status);
                    return;
                }
                readWiFiInfo = TRUE;
                retry++;
                break;
            }
        }
        start = OS_GetTick();
        while (OS_TicksToMilliSeconds(OS_GetTick() - start) < 5000) {
            OS_LockMutex(&DWCauth->mutex);
            if (DWCauth->abort == TRUE) {
                DWCauth->result.returncode = 20100;
                OS_UnlockMutex(&DWCauth->mutex);
                DWCi_Auth_SetError(DWCAUTH_E_ABORT);
                return;
            }
            OS_UnlockMutex(&DWCauth->mutex);
            OS_Sleep(5000);
        }
        DWC_Http_Destroy(DWCauth->http);
        OS_LockMutex(&DWCauth->mutex);
        DWCauth->error = DWCi_Auth_Start(readWiFiInfo);
        if (DWCauth->error) {
            DWCauth->result.returncode = 20100;
            OS_UnlockMutex(&DWCauth->mutex);
            return;
        }
        OS_UnlockMutex(&DWCauth->mutex);
    }
}

static DWCAuthError DWCi_Auth_ParseHttp (void)
{
    DWCAuthAlloc alloc = DWCauth->param.alloc;
    DWCAuthFree free = DWCauth->param.free;
    void * bmwork;
    int returncode;

    if (DWC_Http_ParseResult(DWCauth->http, FALSE) != TRUE) {
        DWCauth->result.returncode = 20100;
        return DWCAUTH_E_NASPARSEERR;
    }
    if (DWCi_Auth_FillResult() != DWCAUTH_E_NOERR) {
        return DWCAUTH_E_NASPARSEERR;
    }
    returncode = DWCauth->result.returncode;
    if (returncode < 20100) {
        if (returncode == 20002) {
            bmwork = alloc((unsigned long)"ALLOC bmwork", 0x700 + 31);
            if (!bmwork) {
                DWCauth->result.returncode = 20100;
                return DWCAUTH_E_MEMERR;
            }
            if (DWCi_AUTH_UpDateWiFiID(&DWCauthwifiinfo, (void *)(((u32)bmwork + 31) & ~31)) != TRUE) {
                free((unsigned long)"FREE bmwork", bmwork, 0);
                DWCauth->result.returncode = 20100;
                return DWCAUTH_E_BMERR;
            }
            free((unsigned long)"FREE bmwork", bmwork, 0);
        }
        return DWCAUTH_E_FINISH;
    }
    switch (returncode) {
    case 20104:
        DWCi_AUTH_RemakeWiFiID(&DWCauthwifiinfo);
        DWCauth->result.returncode = 20104;
        return DWCAUTH_E_NASALREADYEXIST;
    case 20108:
        bmwork = alloc((unsigned long)"ALLOC bmwork", 0x700);
        if (!bmwork) {
            DWCauth->result.returncode = 20108;
            return DWCAUTH_E_NASACCTEXPIRE;
        }
        DWCi_AUTH_MakeWiFiID((void *)(((u32)bmwork + 31) & ~31));
        free((unsigned long)"FREE bmwork", bmwork, 0);
        DWCauth->result.returncode = 20108;
        return DWCAUTH_E_NASACCTEXPIRE;
    default:
        return DWCAUTH_E_NASERR;
    }
}

static DWCAuthError DWCi_Auth_FillResult (void)
{
    char * end = NULL;
    long httpresult;
    long returncd;
    DWCAuth * work;

    end = DWC_Http_GetResult(DWCauth->http, "Date");
    if (end != NULL) {
        DWC_Auth_SetNasTimeDiff(end);
    }
    end = NULL;
    errno = 0;
    httpresult = atol(DWC_Http_GetResult(DWCauth->http, "httpresult"));
    if (errno == ERANGE) {
        DWCauth->result.returncode = 20101;
        return DWCAUTH_E_HTTPPARSEERR;
    }
    if (httpresult != 200) {
        DWCauth->result.returncode = httpresult + 23000;
        return DWCAUTH_E_NASERR;
    }
    if (DWC_Http_GetBase64DecodedResult(DWCauth->http, "returncd", DWCauth->result.retcode, sizeof(DWCauth->result.retcode)) <= 0) {
        DWCauth->result.returncode = 20101;
        return DWCAUTH_E_NASPARSEERR;
    }
    returncd = strtol(DWCauth->result.retcode, &end, 10);
    work = DWCauth;
    if (end != work->result.retcode + strlen(work->result.retcode)) {
        work->result.returncode = 20101;
        return DWCAUTH_E_HTTPPARSEERR;
    }
    work->result.returncode = returncd + 20000;
    if (returncd < 100) {
        DWCauth->result.token[0] = 0;
        DWCauth->result.locator[0] = 0;
        DWCauth->result.challenge[0] = 0;
        DWCauth->result.datetime[0] = 0;
        DWCauth->result.cookie[0] = 0;
        DWC_Http_GetBase64DecodedResult(DWCauth->http, "token", DWCauth->result.token, sizeof(DWCauth->result.token));
        DWC_Http_GetBase64DecodedResult(DWCauth->http, "locator", DWCauth->result.locator, sizeof(DWCauth->result.locator));
        DWC_Http_GetBase64DecodedResult(DWCauth->http, "challenge", DWCauth->result.challenge, sizeof(DWCauth->result.challenge));
        DWC_Http_GetBase64DecodedResult(DWCauth->http, "datetime", DWCauth->result.datetime, sizeof(DWCauth->result.datetime));
        DWC_Http_GetRawResult(DWCauth->http, "Set-Cookie", DWCauth->result.cookie, sizeof(DWCauth->result.cookie));
        DWCauth->result.cookie[43] = 0;
        if (returncd != 40) {
            DWCauthingamesncheckresult = DWC_AUTH_INGAMESN_VALID;
        } else {
            DWCauthingamesncheckresult = DWC_AUTH_INGAMESN_INVALID;
        }
    }
    return DWCAUTH_E_NOERR;
}

static DWCAuthError DWCi_Auth_Prepare_FirstPost (DWCHttp * http, const char * gsbrcd, const u16 * ingamesn)
{
    DWCCalInfo info;

    if (DWCauthwifiinfo.attestedUserId == 0) {
        if (DWC_Http_Add_PostBase64Item(http, "action", "acctcreate", strlen("acctcreate")) != DWCHTTP_E_NOERR) {
            return DWCAUTH_E_CANTADDPOSTITEM;
        }
    } else {
        if (DWC_Http_Add_PostBase64Item(http, "action", "login", strlen("login")) != DWCHTTP_E_NOERR) {
            return DWCAUTH_E_CANTADDPOSTITEM;
        }
        if (DWC_Http_Add_PostBase64Item(http, "gsbrcd", gsbrcd, strlen(gsbrcd)) != DWCHTTP_E_NOERR) {
            return DWCAUTH_E_CANTADDPOSTITEM;
        }
    }
    if (!DWC_Auth_GetCalInfoFromWiFiInfo(&info, &DWCauthwifiinfo)) {
        return DWCAUTH_E_CALERR;
    }
    if (!DWC_Auth_SetCalInfoToHttp(http, &info, DWCishotspot)) {
        return DWCAUTH_E_CANTADDPOSTITEM;
    }
    if (DWCauthiswfc == TRUE) {
        if (DWC_Http_Add_PostBase64Item(http, "iswfc", "Y", strlen("Y")) != DWCHTTP_E_NOERR) {
            return DWCAUTH_E_CANTADDPOSTITEM;
        }
    }
    if (wcslen(ingamesn) != 0) {
        if (DWC_Http_Add_PostBase64Item(http, "ingamesn", (const char *)ingamesn, wcslen(ingamesn) * 2) != DWCHTTP_E_NOERR) {
            return DWCAUTH_E_CANTADDPOSTITEM;
        }
    }
    return DWCAUTH_E_NOERR;
}

static void DWCi_Auth_SetError (DWCAuthError error)
{
    OS_LockMutex(&DWCauth->mutex);
    DWCauth->error = error;
    OS_UnlockMutex(&DWCauth->mutex);
}
