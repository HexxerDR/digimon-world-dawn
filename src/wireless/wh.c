/* arm9 0x020DA278-0x020DBDA0, 60 functions, with the file's own variables (.data 0x0212ED18-0x0212F844, .bss 0x021F81E0-0x021FA820).
 * The wireless helper of the SDK (wh.c): starts and ends the wireless as parent or child, scans, measures the channels.
 * Flags: -ipa file -str noreuse (the ROM reaches the variables from the start of the .bss; three texts stand more than once).
 * Names: eleven functions are named in the log texts of this file; the others are called as in its twin dwc_mov_wh.c
 * (DWCi_MOV_WH_..., names of the library's public code) or follow the same pattern. A function "StateIn..." starts a step of the
 * library WM, "StateOut..." is called at its end. The end of one step starts the next one, so one call of WH_ParentConnect goes
 * through SetParentParam, StartParent, StartParentMP to data sharing. */
#include "types.h"
#include "shared/nitro_sdk.h"
#include "shared/wireless.h"

/* ---- constants: numbers of the wireless library (names from the texts below and the SDK) ---- */

/* Results of the functions WM_ and errcode in the callbacks */
enum {
    WM_ERRCODE_SUCCESS = 0,
    WM_ERRCODE_FAILED = 1,
    WM_ERRCODE_OPERATING = 2,           /* started, the callback will come */
    WM_ERRCODE_ILLEGAL_STATE = 3,
    WM_ERRCODE_NO_DATASET = 5,
    WM_ERRCODE_NO_CHILD = 7,
    WM_ERRCODE_FIFO_ERROR = 8,
    WM_ERRCODE_TIMEOUT = 9,
    WM_ERRCODE_NO_ENTRY = 11,
    WM_ERRCODE_OVER_MAX_ENTRY = 12,
    WM_ERRCODE_INVALID_POLLBITMAP = 13,
    WM_ERRCODE_SEND_FAILED = 15
};

/* state in the callbacks */
enum {
    WM_STATECODE_PARENT_START = 0,
    WM_STATECODE_BEACON_SENT = 2,
    WM_STATECODE_SCAN_START = 3,
    WM_STATECODE_PARENT_NOT_FOUND = 4,
    WM_STATECODE_PARENT_FOUND = 5,
    WM_STATECODE_CONNECT_START = 6,
    WM_STATECODE_CONNECTED = 7,
    WM_STATECODE_BEACON_LOST = 8,
    WM_STATECODE_DISCONNECTED = 9,
    WM_STATECODE_MP_START = 10,
    WM_STATECODE_MPEND_IND = 11,
    WM_STATECODE_MP_IND = 12,
    WM_STATECODE_MPACK_IND = 13,
    WM_STATECODE_DISCONNECTED_FROM_MYSELF = 26,
    WM_STATECODE_COUNT = 27
};

/* WmStartScanCallback.attribute */
enum {
    WM_ATTRIBUTE_ENTRY = 1,             /* the parent takes players */
    WM_ATTRIBUTE_DOWNLOAD_PLAY = 2
};

enum {
    MAX_CHANNEL = 16,
    NO_CHANNEL_INFO = 0x8000,           /* WM_GetAllowedChannel: the library is not started */
    DATA_SHARING_PORT = 13,             /* key sharing uses the same one */
    DATA_SHARING_SIZE = 0x70,           /* bytes of each console: one WirelessPacket */
    PARENT_MAX_SIZE = 4 + 2 * DATA_SHARING_SIZE,    /* what the parent sends: a head and the data of both consoles */
    BSS_DESC_SIZE = 0xc0,
    GAME_INFO_HEAD_SIZE = 16,           /* a parent with less has no game information */
    GAME_INFO_MAGIC_NUMBER = 1
};

/* WM_MeasureChannel */
enum {
    MEASURE_MODE = 3,
    MEASURE_THRESHOLD = 17,
    MEASURE_TIME = 30,                  /* milliseconds */
    MORE_THAN_BUSY = 101                /* sChannelBusyRatio at the start: more than any measured one, percent */
};

/* the random number of the SDK's helper: rand = rand * RANDOM_FACTOR + RANDOM_ADDEND */
enum {
    RANDOM_FACTOR = 69069,
    RANDOM_ADDEND = 12345
};

/* ---- types: what the wireless library hands to the callbacks (names from the SDK) ---- */

typedef struct WmCallback {
    u16 apiid;
    u16 errcode;
} WmCallback;

typedef struct WmStartParentCallback {
    u16 apiid;
    u16 errcode;
    u8 pad4[4];
    u16 state;              /* 0x08 */
    u8 padA[6];
    u16 aid;                /* 0x10 */
} WmStartParentCallback;

typedef struct WmStartMPCallback {
    u16 apiid;
    u16 errcode;
    u16 state;
} WmStartMPCallback;

typedef struct WmStartScanCallback {
    u16 apiid;
    u16 errcode;
    u8 pad4[4];
    u16 state;              /* 0x08 */
    u8 macAddress[6];       /* 0x0a */
    u8 pad10[0x26];
    u16 gameInfoLength;     /* 0x36 */
    u16 magicNumber;        /* 0x38 */
    u8 pad3A[2];
    u32 ggid;               /* 0x3c */
    u8 pad40[3];
    u8 attribute;           /* 0x43: WM_ATTRIBUTE_ */
} WmStartScanCallback;

typedef struct WmStartConnectCallback {
    u16 apiid;
    u16 errcode;
    u8 pad4[4];
    u16 state;              /* 0x08 */
    u16 aid;                /* 0x0a */
} WmStartConnectCallback;

typedef struct WmMeasureChannelCallback {
    u16 apiid;
    u16 errcode;
    u8 pad4[4];
    u16 channel;            /* 0x08 */
    u16 ccaBusyRatio;       /* 0x0a */
} WmMeasureChannelCallback;

/* ---- types: what this file hands to the wireless library ---- */

/* 0x40 bytes */
typedef struct WmParentParam {
    u16 *userGameInfo;
    u16 userGameInfoLength; /* 0x04 */
    u16 pad6;
    u32 ggid;               /* 0x08 */
    u16 tgid;               /* 0x0c */
    u16 entryFlag;          /* 0x0e */
    u16 maxEntry;           /* 0x10 */
    u16 multiBootFlag;      /* 0x12 */
    u16 ksFlag;             /* 0x14 */
    u16 csFlag;             /* 0x16 */
    u16 beaconPeriod;       /* 0x18 */
    u16 pad1A[0xc];
    u16 channel;            /* 0x32 */
    u16 parentMaxSize;      /* 0x34 */
    u16 childMaxSize;       /* 0x36 */
    u16 pad38[4];
} WmParentParam;

/* 0x20 bytes */
typedef struct WmScanParam {
    void *scanBuf;
    u16 channel;            /* 0x04 */
    u16 maxChannelTime;     /* 0x06 */
    u16 bssid[3];           /* 0x08 */
    u16 padE[9];
} WmScanParam;

/* Answers of WH_StateInEndChildKeyShare and WH_Initialize. Enums, because the ROM sets the 0 before the 1 there; with a BOOL the
 * compiler turns the two round */
typedef enum {
    END_FAILED,
    END_STARTED
} EndResult;

typedef enum {
    INIT_FAILED,
    INIT_STARTED
} InitResult;

/* ---- the functions of this file ---- */

const char *WH_GetWMStateCodeName(u32 stateCode);
void WH_ChangeSysState(s32 state);
void WH_SetError(s32 errcode);
s32 WH_StateInSetParentParam(void);
void WH_StateOutSetParentParam(WmCallback *cb);
s32 WH_StateInSetParentWEPKey(void);
void WH_StateOutSetParentWEPKey(WmCallback *cb);
s32 WH_StateInStartParent(void);
void WH_StateOutStartParent(WmStartParentCallback *cb);
s32 WH_StateInStartParentMP(void);
void WH_StateOutStartParentMP(void *arg);
s32 WH_StateInStartParentKeyShare(void);
s32 WH_StateInEndParentKeyShare(void);
s32 WH_StateInEndParentMP(void);
void WH_StateOutEndParentMP(WmCallback *cb);
s32 WH_StateInEndParent(void);
void WH_StateOutEndParent(WmCallback *cb);
s32 WH_StateInStartScan(void);
void WH_StateOutStartScan(WmStartScanCallback *cb);
s32 WH_StateInEndScan(void);
void WH_StateOutEndScan(WmCallback *cb);
s32 WH_StateInSetChildWEPKey(void);
void WH_StateOutSetChildWEPKey(WmCallback *cb);
s32 WH_StateInStartChild(void);
void WH_StateOutStartChild(WmStartConnectCallback *cb);
s32 WH_StateInStartChildMP(void);
void WH_StateOutStartChildMP(void *arg);
s32 WH_StateInStartChildKeyShare(void);
s32 WH_StateInEndChildKeyShare(void);
s32 WH_StateInEndChildMP(void);
void WH_StateOutEndChildMP(WmCallback *cb);
s32 WH_StateInEndChild(void);
void WH_StateOutEndChild(WmCallback *cb);
s32 WH_StateInReset(void);
void WH_StateOutReset(WmCallback *cb);
void WH_StateOutEnd(WmCallback *cb);
u16 WH_StateInMeasureChannel(u16 channel);
void WH_StateOutMeasureChannel(WmMeasureChannelCallback *cb);
s32 WH_MeasureChannel(void *callback, u16 channel);
s16 WH_SelectChannel(u16 bitmap);
void WH_IndicateHandler(WmCallback *cb);
s32 WH_StateInInitialize(void);
void WH_StateOutInitialize(WmCallback *cb);
void WH_Reset(void);

/* ---- variables ---- */

/* 0x021F8280 how this console works as parent */
static WmParentParam sParentParam __attribute__((aligned(32)));
/* 0x021F81F0 WH_SYSSTATE_, index into sSysStateNames */
static s32 sSysState = WH_SYSSTATE_STOP;
/* 0x021F8218 WH_CONNECTMODE_: 0, 2, 4 = parent, 1, 3, 5 = child */
static s32 sConnectMode;
/* 0x021F821C only set to 0; where the SDK keeps its receive function */
static s32 sUnusedAtStart;
/* 0x021F8214 its answer 0 = refuse this child. Nobody sets it */
static s32 (*sJudgeAcceptFunc)(void *callback);
/* 0x021F81EA own number, 0 = parent */
static u16 sMyAid;
/* 0x021F81E6 connected consoles, one bit each */
static u16 sConnectBitmap;
/* 0x021F8200 last error, WM_ERRCODE_ or WH_ERRCODE_ */
static s32 sErrCode;
/* 0x021F820C random number */
static u32 sRand;
/* 0x021F81E8 the measured channel that was chosen */
static u16 sChannel;
/* 0x021F81E2 how busy the channels of sChannelBitmap are, percent */
static u16 sChannelBusyRatio;
/* 0x021F81E0 the least busy channels, one bit each */
static u16 sChannelBitmap;
/* 0x021F9920 work of the wireless library */
static u8 sWmBuffer[0xf00] __attribute__((aligned(32)));
/* 0x021F95E0 */
static u8 sSendBuffer[0x100] __attribute__((aligned(32)));
/* 0x021F96E0 */
static u8 sRecvBuffer[0x240] __attribute__((aligned(32)));
/* 0x021F8208 bytes used of sSendBuffer */
static s32 sSendBufferSize;
/* 0x021F8210 bytes used of sRecvBuffer */
static s32 sRecvBufferSize;
/* 0x021F82C0 WMBssDesc: the parent found */
static u16 sBssDesc[BSS_DESC_SIZE / 2] __attribute__((aligned(32)));
/* 0x021F8260 what is scanned */
static WmScanParam sScanParam __attribute__((aligned(32)));
/* 0x021F81F4 called for each parent found */
static void (*sScanCallback)(void *bssDesc);
/* 0x021F81E4 channel to scan, 0 = all */
static u16 sScanChannel;
/* 0x021F81EC 1 = connect to the first parent found. Nobody sets it */
static u16 sAutoConnectFlag;
/* 0x021F95C0 SSID */
static u8 sConnectionSsid[0x18];
/* 0x021F8220 1 = report PictoChat too. Nobody sets it */
static s32 sFindPictochat = 0;
/* 0x021F81FC makes the key of a parent, 0 = no key */
static u16 (*sParentWEPKeyGenerator)(u16 *key, void *param) = NULL;
/* 0x021F8204 makes the key of a child, 0 = no key */
static u16 (*sChildWEPKeyGenerator)(u16 *key, void *bssDesc) = NULL;
/* 0x021F8240 WEP key */
static u16 sWEPKey[10] __attribute__((aligned(32)));
/* 0x021F8DA0 WMDataSharingInfo */
static u32 sDataSharingInfo[0x208] __attribute__((aligned(32)));
/* 0x021F8380 WMDataSet */
static u16 sDataSet[0x100] __attribute__((aligned(32)));
/* 0x021F8580 WMKeySetBuf */
static u32 sKeySetBuffer[0x208] __attribute__((aligned(32)));
/* 0x021F81F8 log. Nobody sets it */
static void (*sTrace)(const char *text, ...) = NULL;

/* ---- functions ---- */

/* 0x020DA278 name of a state code of the library, for the log */
const char *WH_GetWMStateCodeName(u32 stateCode)
{
    /* 0x0212F308 Names of the error codes. NOBODY READS THIS TABLE, but the ROM holds it here. UNDECIDABLE: its real function; most
     * likely one that the linker dropped (the SDK's WH_GetWMErrCodeName). It stands here so that it is in the ROM's place */
    static const char *sErrCodeNames[23] = {
        "WM_ERRCODE_SUCCESS",
        "WM_ERRCODE_FAILED",
        "WM_ERRCODE_OPERATING",
        "WM_ERRCODE_ILLEGAL_STATE",
        "WM_ERRCODE_WM_DISABLE",
        "WM_ERRCODE_NO_DATASET",
        "WM_ERRCODE_INVALID_PARAM",
        "WM_ERRCODE_NO_CHILD",
        "WM_ERRCODE_FIFO_ERROR",
        "WM_ERRCODE_TIMEOUT",
        "WM_ERRCODE_SEND_QUEUE_FULL",
        "WM_ERRCODE_NO_ENTRY",
        "WM_ERRCODE_OVER_MAX_ENTRY",
        "WM_ERRCODE_INVALID_POLLBITMAP",
        "WM_ERRCODE_NO_DATA",
        "WM_ERRCODE_SEND_FAILED",
        "WM_ERRCODE_DCF_TEST",
        "WM_ERRCODE_WL_INVALID_PARAM",
        "WM_ERRCODE_WL_LENGTH_ERR",
        "WM_ERRCODE_FLASH_ERROR",
        "WH_ERRCODE_DISCONNECTED",
        "WH_ERRCODE_PARENT_NOT_FOUND",
        "WH_ERRCODE_NO_RADIO"
    };
    /* 0x0212F364 Names of the state codes of the library */
    static const char *sStateCodeNames[WM_STATECODE_COUNT] = {
        "WM_STATECODE_PARENT_START",
        "N/A",
        "WM_STATECODE_BEACON_SENT",
        "WM_STATECODE_SCAN_START",
        "WM_STATECODE_PARENT_NOT_FOUND",
        "WM_STATECODE_PARENT_FOUND",
        "WM_STATECODE_CONNECT_START",
        "WM_STATECODE_CONNECTED",
        "WM_STATECODE_BEACON_LOST",
        "WM_STATECODE_DISCONNECTED",
        "WM_STATECODE_MP_START",
        "WM_STATECODE_MPEND_IND",
        "WM_STATECODE_MP_IND",
        "WM_STATECODE_MPACK_IND",
        "WM_STATECODE_DCF_START",
        "WM_STATECODE_DCF_IND",
        "WM_STATECODE_BEACON_RECV",
        "WM_STATECODE_DISASSOCIATE",
        "WM_STATECODE_REASSOCIATE",
        "WM_STATECODE_AUTHENTICATE",
        "WM_STATECODE_PORT_SEND",
        "WM_STATECODE_PORT_RECV",
        "WM_STATECODE_FIFO_ERROR",
        "WM_STATECODE_INFORMATION",
        "WM_STATECODE_UNKNOWN",
        "WM_STATECODE_PORT_INIT",
        "WM_STATECODE_DISCONNECTED_FROM_MYSELF"
    };

    if (stateCode < WM_STATECODE_COUNT) {
        return sStateCodeNames[stateCode];
    }
    return "N/A";
}

/* 0x020DA294 state: WH_SYSSTATE_. The log has no name for WH_SYSSTATE_FATAL */
void WH_ChangeSysState(s32 state)
{
    /* 0x0212F2E0 names of the states */
    static const char *sSysStateNames[10] = {
        "WH_SYSSTATE_STOP",
        "WH_SYSSTATE_IDLE",
        "WH_SYSSTATE_SCANNING",
        "WH_SYSSTATE_BUSY",
        "WH_SYSSTATE_CONNECTED",
        "WH_SYSSTATE_DATASHARING",
        "WH_SYSSTATE_KEYSHARING",
        "WH_SYSSTATE_MEASURECHANNEL",
        "WH_SYSSTATE_CONNECT_FAIL",
        "WH_SYSSTATE_ERROR"
    };

    if (sTrace != 0) {
        sTrace("%s -> ", sSysStateNames[sSysState]);
    }
    sSysState = state;
    if (sTrace != 0) {
        sTrace("%s\n", sSysStateNames[state]);
    }
}

/* 0x020DA2F8 keeps the error for WH_GetLastError; once the state is ERROR or FATAL the first one stays */
void WH_SetError(s32 errcode)
{
    if (sSysState == WH_SYSSTATE_ERROR || sSysState == WH_SYSSTATE_FATAL) {
        return;
    }
    sErrCode = errcode;
}

/* 0x020DA314 parent, first step: gives sParentParam to the library */
s32 WH_StateInSetParentParam(void)
{
    s32 result;

    WH_ChangeSysState(WH_SYSSTATE_BUSY);
    result = WM_SetParentParameter((void *)WH_StateOutSetParentParam, &sParentParam);
    if (result != WM_ERRCODE_OPERATING) {
        WH_SetError(result);
        WH_ChangeSysState(WH_SYSSTATE_ERROR);
        return 0;
    }
    return 1;
}

/* 0x020DA354 goes on with the key or, without one, with the start of the parent */
void WH_StateOutSetParentParam(WmCallback *cb)
{
    if (cb->errcode != WM_ERRCODE_SUCCESS) {
        WH_SetError(cb->errcode);
        WH_ChangeSysState(WH_SYSSTATE_ERROR);
        return;
    }
    if (sParentWEPKeyGenerator != 0) {
        if (WH_StateInSetParentWEPKey() == 0) {
            WH_ChangeSysState(WH_SYSSTATE_ERROR);
        }
    } else {
        if (WH_StateInStartParent() == 0) {
            WH_ChangeSysState(WH_SYSSTATE_ERROR);
        }
    }
}

/* 0x020DA3B8 makes the parent's key and hands it to the library */
s32 WH_StateInSetParentWEPKey(void)
{
    s32 result;
    u16 wepMode;

    WH_ChangeSysState(WH_SYSSTATE_BUSY);
    wepMode = sParentWEPKeyGenerator(sWEPKey, &sParentParam);
    result = WM_SetWEPKey((void *)WH_StateOutSetParentWEPKey, wepMode, sWEPKey);
    if (result == WM_ERRCODE_OPERATING) {
        return 1;
    }
    WH_SetError(result);
    WH_ChangeSysState(WH_SYSSTATE_ERROR);
    return 0;
}

/* 0x020DA418 goes on with the start of the parent */
void WH_StateOutSetParentWEPKey(WmCallback *cb)
{
    if (cb->errcode != WM_ERRCODE_SUCCESS) {
        WH_SetError(cb->errcode);
        WH_ChangeSysState(WH_SYSSTATE_ERROR);
        return;
    }
    if (WH_StateInStartParent() == 0) {
        WH_ChangeSysState(WH_SYSSTATE_ERROR);
    }
}

/* 0x020DA450 from here on other consoles can find this one */
s32 WH_StateInStartParent(void)
{
    s32 result;

    if (sSysState == WH_SYSSTATE_CONNECTED || sSysState == WH_SYSSTATE_DATASHARING || sSysState == WH_SYSSTATE_KEYSHARING) {
        return 1;
    }
    result = WM_StartParent((void *)WH_StateOutStartParent);
    if (result != WM_ERRCODE_OPERATING) {
        WH_SetError(result);
        return 0;
    }
    sMyAid = 0;
    sConnectBitmap = 1;
    return 1;
}

/* 0x020DA4A8 comes when the parent runs, and again whenever a child comes or goes */
void WH_StateOutStartParent(WmStartParentCallback *cb)
{
    u16 aidBit = 1 << cb->aid;
    u16 state;
    s32 result;

    if (cb->errcode != WM_ERRCODE_SUCCESS) {
        WH_SetError(cb->errcode);
        WH_ChangeSysState(WH_SYSSTATE_ERROR);
        return;
    }
    state = cb->state;
    switch (state) {
    case WM_STATECODE_CONNECTED:
        if (sTrace != 0) {
            sTrace("StartParent - new child (aid 0x%x) connected\n", cb->aid);
        }
        if (sJudgeAcceptFunc != 0 && sJudgeAcceptFunc(cb) == 0) {
            result = WM_Disconnect(0, cb->aid);
            if (result == WM_ERRCODE_OPERATING) {
                return;
            }
            WH_SetError(result);
            WH_ChangeSysState(WH_SYSSTATE_ERROR);
            return;
        }
        sConnectBitmap |= aidBit;
        return;
    case WM_STATECODE_DISCONNECTED:
        if (sTrace != 0) {
            sTrace("StartParent - child (aid 0x%x) disconnected\n", cb->aid);
        }
        sConnectBitmap &= ~aidBit;
        return;
    case WM_STATECODE_DISCONNECTED_FROM_MYSELF:
        if (sTrace != 0) {
            sTrace("StartParent - child (aid 0x%x) disconnected from myself\n", cb->aid);
        }
        return;
    case WM_STATECODE_PARENT_START:
        if (WH_StateInStartParentMP() == 0) {
            WH_ChangeSysState(WH_SYSSTATE_ERROR);
        }
        return;
    case WM_STATECODE_BEACON_SENT:
        return;
    default:
        if (sTrace != 0) {
            sTrace("unknown indicate, state = %d\n", state);
        }
        return;
    }
}

/* 0x020DA630 starts the exchange of data with the children (MP); from then on the state is WH_SYSSTATE_CONNECTED */
s32 WH_StateInStartParentMP(void)
{
    s32 result;

    if (sSysState == WH_SYSSTATE_CONNECTED || sSysState == WH_SYSSTATE_KEYSHARING || sSysState == WH_SYSSTATE_DATASHARING) {
        return 1;
    }
    WH_ChangeSysState(WH_SYSSTATE_CONNECTED);
    result = WM_StartMP((void *)WH_StateOutStartParentMP, (u16 *)sRecvBuffer, sRecvBufferSize, (u16 *)sSendBuffer,
                        sSendBufferSize, 1);
    if (result == WM_ERRCODE_OPERATING) {
        return 1;
    }
    WH_SetError(result);
    return 0;
}

/* 0x020DA6C4 last step of the parent: starts key sharing or data sharing, by sConnectMode */
void WH_StateOutStartParentMP(void *arg)
{
    WmStartMPCallback *cb = arg;

    if (cb->errcode != WM_ERRCODE_SUCCESS) {
        WH_SetError(cb->errcode);
        WH_ChangeSysState(WH_SYSSTATE_ERROR);
        return;
    }
    switch (cb->state) {
    case WM_STATECODE_MP_START:
        if (sConnectMode == WH_CONNECTMODE_KS_PARENT) {
            if (sSysState == WH_SYSSTATE_CONNECTED) {
                if (WH_StateInStartParentKeyShare() != 0) {
                    return;
                }
                if (sTrace != NULL) {
                    sTrace("WH_StateInStartParentKeyShare failed\n");
                }
                WH_ChangeSysState(WH_SYSSTATE_ERROR);
                return;
            }
            if (sSysState == WH_SYSSTATE_KEYSHARING) {
                return;
            }
        } else if (sConnectMode == WH_CONNECTMODE_DS_PARENT) {
            /* parent and child 1; a variable, because the ROM loads the 3 before the 13 */
            u16 aidBitmap = 3;
            s32 result = WM_StartDataSharing(sDataSharingInfo, DATA_SHARING_PORT, aidBitmap, DATA_SHARING_SIZE, 1);

            if (result != WM_ERRCODE_SUCCESS) {
                WH_SetError(result);
                WH_ChangeSysState(WH_SYSSTATE_ERROR);
                return;
            }
            WH_ChangeSysState(WH_SYSSTATE_DATASHARING);
            return;
        }
        WH_ChangeSysState(WH_SYSSTATE_CONNECTED);
        return;
    case WM_STATECODE_MPEND_IND:
        break;
    case WM_STATECODE_MP_IND:
    case WM_STATECODE_MPACK_IND:
    default:
        if (sTrace != NULL) {
            sTrace("unknown indicate, state = %d\n", cb->state);
        }
        break;
    }
}

/* 0x020DA7E8 shares the keys pressed with the children (WH_CONNECTMODE_KS_PARENT) */
s32 WH_StateInStartParentKeyShare(void)
{
    s32 result;

    WH_ChangeSysState(WH_SYSSTATE_KEYSHARING);
    result = WM_StartKeySharing(sKeySetBuffer, DATA_SHARING_PORT);
    if (result != WM_ERRCODE_SUCCESS) {
        WH_SetError(result);
        return 0;
    }
    return 1;
}

/* 0x020DA81C ends that and goes on with the end of the parent */
s32 WH_StateInEndParentKeyShare(void)
{
    s32 result = WM_EndKeySharing(sKeySetBuffer);

    if (result != WM_ERRCODE_SUCCESS) {
        WH_SetError(result);
        return 0;
    }
    if (WH_StateInEndParentMP() == 0) {
        if (sTrace != 0) {
            sTrace("WH_StateInEndParentMP failed\n");
        }
        WH_Reset();
        return 0;
    }
    return 1;
}

/* 0x020DA880 first step of the parent's end */
s32 WH_StateInEndParentMP(void)
{
    s32 result;

    WH_ChangeSysState(WH_SYSSTATE_BUSY);
    result = WM_EndMP((void *)WH_StateOutEndParentMP);
    if (result != WM_ERRCODE_OPERATING) {
        WH_SetError(result);
        return 0;
    }
    return 1;
}

/* 0x020DA8B0 second step: the parent itself */
void WH_StateOutEndParentMP(WmCallback *cb)
{
    if (cb->errcode != WM_ERRCODE_SUCCESS) {
        WH_SetError(cb->errcode);
        WH_Reset();
        return;
    }
    if (WH_StateInEndParent() != 0) {
        return;
    }
    if (sTrace != 0) {
        sTrace("WH_StateInEndParent failed\n");
    }
    WH_Reset();
}

/* 0x020DA900 the console can no longer be found */
s32 WH_StateInEndParent(void)
{
    s32 result = WM_EndParent((void *)WH_StateOutEndParent);

    if (result != WM_ERRCODE_OPERATING) {
        WH_SetError(result);
        return 0;
    }
    return 1;
}

/* 0x020DA928 the parent has ended, back to WH_SYSSTATE_IDLE */
void WH_StateOutEndParent(WmCallback *cb)
{
    if (cb->errcode != WM_ERRCODE_SUCCESS) {
        WH_SetError(cb->errcode);
    } else {
        WH_ChangeSysState(WH_SYSSTATE_IDLE);
    }
}

/* 0x020DA94C looks for parents until WH_EndScan. callback gets the WMBssDesc of each one of this game (sParentParam.ggid) that takes
 * players. address: MAC address, all 0xff = every one. channel: 0 = all */
s32 WH_StartScan(void (*callback)(void *bssDesc), const u16 *address, u16 channel)
{
    /* a check of the SDK in one expression, here and in the three other places: with an if the bytes differ */
    (sSysState == WH_SYSSTATE_IDLE) || (OS_Terminate(), 0);
    WH_ChangeSysState(WH_SYSSTATE_SCANNING);
    sScanCallback = callback;
    sScanChannel = channel;
    sScanParam.channel = 0;
    sAutoConnectFlag = 0;
    sScanParam.bssid[2] = address[2];
    sScanParam.bssid[1] = address[1];
    sScanParam.bssid[0] = address[0];
    if (WH_StateInStartScan() != 0) {
        return 1;
    }
    WH_ChangeSysState(WH_SYSSTATE_ERROR);
    return 0;
}

/* 0x020DA9D0 scans one channel: the next allowed one, or always sScanChannel */
s32 WH_StateInStartScan(void)
{
    s32 result;             /* first the allowed channels, one bit each */

    (sSysState == WH_SYSSTATE_SCANNING) || (OS_Terminate(), 0);
    result = WM_GetAllowedChannel();
    if (result == NO_CHANNEL_INFO) {
        WH_SetError(WM_ERRCODE_ILLEGAL_STATE);
        return 0;
    }
    if (result == 0) {
        WH_SetError(WH_ERRCODE_NO_RADIO);
        return 0;
    }
    if (sScanChannel == 0) {
        for (;;) {
            sScanParam.channel++;
            if (sScanParam.channel > MAX_CHANNEL) {
                sScanParam.channel = 1;
            }
            if ((result & (1 << (sScanParam.channel - 1))) != 0) {
                break;
            }
        }
    } else {
        sScanParam.channel = sScanChannel;
    }
    sScanParam.maxChannelTime = WM_GetDispersionScanPeriod();
    sScanParam.scanBuf = sBssDesc;
    result = WM_StartScan((void *)WH_StateOutStartScan, &sScanParam);
    if (result == WM_ERRCODE_OPERATING) {
        return 1;
    }
    WH_SetError(result);
    return 0;
}

/* 0x020DAAB0 the scan of one channel is over: reports the parent found and scans the next channel, or ends the scan if WH_EndScan
 * was called */
void WH_StateOutStartScan(WmStartScanCallback *cb)
{
    BOOL hasGameInfo;

    if (cb->errcode != WM_ERRCODE_SUCCESS) {
        WH_SetError(cb->errcode);
        WH_ChangeSysState(WH_SYSSTATE_ERROR);
        return;
    }
    if (sSysState != WH_SYSSTATE_SCANNING) {
        sAutoConnectFlag = 0;
        if (WH_StateInEndScan() == 0) {
            WH_ChangeSysState(WH_SYSSTATE_ERROR);
        }
        return;
    }
    switch (cb->state) {
    case WM_STATECODE_SCAN_START:
        return;
    case WM_STATECODE_PARENT_NOT_FOUND:
        break;
    case WM_STATECODE_PARENT_FOUND:
        if (sTrace != 0) {
            sTrace("WH_StateOutStartScan : MAC=%02x%02x%02x%02x%02x%02x ", cb->macAddress[0], cb->macAddress[1],
                   cb->macAddress[2], cb->macAddress[3], cb->macAddress[4], cb->macAddress[5]);
        }
        DC_InvalidateRange(sBssDesc, BSS_DESC_SIZE);
        if (sFindPictochat != 0 && CHT_IsPictochatParent(sBssDesc) != 0) {
            if (sTrace != 0) {
                sTrace("pictochat parent find\n");
            }
            if (sScanCallback != 0) {
                sScanCallback(sBssDesc);
            }
        } else {
            hasGameInfo = FALSE;
            if (cb->gameInfoLength >= GAME_INFO_HEAD_SIZE && cb->magicNumber == GAME_INFO_MAGIC_NUMBER) {
                hasGameInfo = TRUE;
            }
            if (hasGameInfo == FALSE || cb->ggid != sParentParam.ggid) {
                if (sTrace != 0) {
                    sTrace("not my parent ggid \n");
                }
            } else if ((cb->attribute & (WM_ATTRIBUTE_ENTRY | WM_ATTRIBUTE_DOWNLOAD_PLAY)) != WM_ATTRIBUTE_ENTRY) {
                if (sTrace != 0) {
                    sTrace("not recieve entry\n");
                }
            } else {
                if (sTrace != 0) {
                    sTrace("parent find\n");
                }
                if (sScanCallback != 0) {
                    sScanCallback(sBssDesc);
                }
                if (sAutoConnectFlag != 0) {
                    if (WH_StateInEndScan() == 0) {
                        WH_ChangeSysState(WH_SYSSTATE_ERROR);
                    }
                    return;
                }
            }
        }
        break;
    }
    if (WH_StateInStartScan() == 0) {
        WH_ChangeSysState(WH_SYSSTATE_ERROR);
    }
}

/* 0x020DACE0 ends the search; the state is IDLE when it is over */
s32 WH_EndScan(void)
{
    if (sSysState == WH_SYSSTATE_SCANNING) {
        sAutoConnectFlag = 0;
        WH_ChangeSysState(WH_SYSSTATE_BUSY);
        return 1;
    }
    return 0;
}

/* 0x020DAD14 ends the search for parents */
s32 WH_StateInEndScan(void)
{
    s32 result = WM_EndScan((void *)WH_StateOutEndScan);

    if (result != WM_ERRCODE_OPERATING) {
        WH_SetError(result);
        return 0;
    }
    return 1;
}

/* 0x020DAD3C with sAutoConnectFlag it connects to the parent found last */
void WH_StateOutEndScan(WmCallback *cb)
{
    if (cb->errcode != WM_ERRCODE_SUCCESS) {
        WH_SetError(cb->errcode);
        return;
    }
    WH_ChangeSysState(WH_SYSSTATE_IDLE);
    if (sAutoConnectFlag == 0) {
        return;
    }
    if (sChildWEPKeyGenerator != 0) {
        if (WH_StateInSetChildWEPKey() == 0) {
            WH_ChangeSysState(WH_SYSSTATE_ERROR);
        }
        return;
    }
    if (WH_StateInStartChild() != 0) {
        return;
    }
    if (sTrace != 0) {
        sTrace("WH_StateOutEndScan : startchild failed\n");
    }
    WH_ChangeSysState(WH_SYSSTATE_ERROR);
}

/* 0x020DADC8 makes the key for the parent sBssDesc and hands it to the library */
s32 WH_StateInSetChildWEPKey(void)
{
    s32 result;
    u16 wepMode;

    WH_ChangeSysState(WH_SYSSTATE_BUSY);
    wepMode = sChildWEPKeyGenerator(sWEPKey, sBssDesc);
    result = WM_SetWEPKey((void *)WH_StateOutSetChildWEPKey, wepMode, sWEPKey);
    if (result == WM_ERRCODE_OPERATING) {
        return 1;
    }
    WH_SetError(result);
    WH_ChangeSysState(WH_SYSSTATE_ERROR);
    return 0;
}

/* 0x020DAE28 goes on with the connection to the parent */
void WH_StateOutSetChildWEPKey(WmCallback *cb)
{
    if (cb->errcode != WM_ERRCODE_SUCCESS) {
        WH_SetError(cb->errcode);
        WH_ChangeSysState(WH_SYSSTATE_ERROR);
        return;
    }
    if (WH_StateInStartChild() != 0) {
        return;
    }
    if (sTrace != 0) {
        sTrace("WH_StateOutSetChildWEPKey : startchild failed\n");
    }
    WH_ChangeSysState(WH_SYSSTATE_ERROR);
}

/* 0x020DAE80 connects to the parent sBssDesc */
s32 WH_StateInStartChild(void)
{
    s32 result = sSysState; /* first the state, then the result */

    if (result == WH_SYSSTATE_CONNECTED || result == WH_SYSSTATE_KEYSHARING || result == WH_SYSSTATE_DATASHARING) {
        if (sTrace != 0) {
            sTrace("WH_StateInStartChild : already connected?\n");
        }
        return 1;
    }
    WH_ChangeSysState(WH_SYSSTATE_BUSY);
    result = WM_StartConnectEx((void *)WH_StateOutStartChild, sBssDesc, sConnectionSsid, 1, sChildWEPKeyGenerator != 0);
    if (result == WM_ERRCODE_OPERATING) {
        return 1;
    }
    WH_SetError(result);
    return 0;
}

/* 0x020DAF24 comes when the child is connected, and again when the connection ends */
void WH_StateOutStartChild(WmStartConnectCallback *cb)
{
    s32 code;               /* first the error, then the state */
    const char *name;

    if (cb->errcode != WM_ERRCODE_SUCCESS) {
        WH_SetError(cb->errcode);
        code = cb->errcode;
        if (code == WM_ERRCODE_OVER_MAX_ENTRY) {
            WH_ChangeSysState(WH_SYSSTATE_ERROR);
            return;
        }
        if (code == WM_ERRCODE_NO_ENTRY) {
            WH_ChangeSysState(WH_SYSSTATE_ERROR);
            return;
        }
        if (code == WM_ERRCODE_FAILED) {
            WH_ChangeSysState(WH_SYSSTATE_CONNECT_FAIL);
            return;
        }
        WH_ChangeSysState(WH_SYSSTATE_ERROR);
        return;
    }
    code = cb->state;
    if (code == WM_STATECODE_BEACON_LOST) {
        return;
    }
    if (code == WM_STATECODE_CONNECTED) {
        if (sTrace != 0) {
            sTrace("Connect to Parent\n");
        }
        WH_ChangeSysState(WH_SYSSTATE_CONNECTED);
        if (WH_StateInStartChildMP() == 0) {
            if (sTrace != 0) {
                sTrace("WH_StateInStartChildMP failed\n");
            }
            WH_ChangeSysState(WH_SYSSTATE_BUSY);
            return;
        }
        sMyAid = cb->aid;
        return;
    }
    if (code == WM_STATECODE_CONNECT_START) {
        return;
    }
    if (code == WM_STATECODE_DISCONNECTED) {
        if (sTrace != 0) {
            sTrace("Disconnected from Parent\n");
        }
        WH_SetError(WH_ERRCODE_DISCONNECTED);
        WH_ChangeSysState(WH_SYSSTATE_ERROR);
        return;
    }
    if (code == WM_STATECODE_DISCONNECTED_FROM_MYSELF) {
        return;
    }
    if (sTrace != 0) {
        name = WH_GetWMStateCodeName(code);
        sTrace("unknown state %d, %s\n", cb->state, name);
    }
    WH_ChangeSysState(WH_SYSSTATE_ERROR);
}

/* 0x020DB08C starts the exchange of data with the parent (MP) */
s32 WH_StateInStartChildMP(void)
{
    s32 result = WM_StartMP((void *)WH_StateOutStartChildMP, (u16 *)sRecvBuffer, sRecvBufferSize, (u16 *)sSendBuffer,
                            sSendBufferSize, 1);

    if (result == WM_ERRCODE_OPERATING) {
        return 1;
    }
    WH_SetError(result);
    return 0;
}

/* 0x020DB0F8 last step of the child: starts key sharing or data sharing, by sConnectMode */
void WH_StateOutStartChildMP(void *arg)
{
    WmStartMPCallback *cb = arg;

    if (cb->errcode != WM_ERRCODE_SUCCESS) {
        if (cb->errcode == WM_ERRCODE_SEND_FAILED || cb->errcode == WM_ERRCODE_TIMEOUT ||
            cb->errcode == WM_ERRCODE_INVALID_POLLBITMAP) {
            return;
        }
        WH_SetError(cb->errcode);
        WH_ChangeSysState(WH_SYSSTATE_ERROR);
        return;
    }
    switch (cb->state) {
    case WM_STATECODE_MP_START:
        if (sConnectMode == WH_CONNECTMODE_KS_CHILD) {
            if (sSysState == WH_SYSSTATE_KEYSHARING) {
                return;
            }
            if (sSysState == WH_SYSSTATE_CONNECTED) {
                if (WH_StateInStartChildKeyShare() != 0) {
                    return;
                }
                if (sTrace != NULL) {
                    sTrace("WH_StateInStartChildKeyShare failed\n");
                }
                WH_Finalize();
                return;
            }
        } else if (sConnectMode == WH_CONNECTMODE_DS_CHILD) {
            /* parent and child 1; a variable, because the ROM loads the 3 before the 13 */
            u16 aidBitmap = 3;
            s32 result = WM_StartDataSharing(sDataSharingInfo, DATA_SHARING_PORT, aidBitmap, DATA_SHARING_SIZE, 1);

            if (result != WM_ERRCODE_SUCCESS) {
                WH_SetError(result);
                WH_Finalize();
                return;
            }
            if (sTrace != NULL) {
                sTrace("WH_StateOutStartChildMP : WM_StartDataSharing OK\n");
            }
            WH_ChangeSysState(WH_SYSSTATE_DATASHARING);
            return;
        }
        WH_ChangeSysState(WH_SYSSTATE_CONNECTED);
        return;
    case WM_STATECODE_MP_IND:
        break;
    case WM_STATECODE_MPACK_IND:
        break;
    case WM_STATECODE_MPEND_IND:
    default:
        if (sTrace != NULL) {
            sTrace("unknown indicate, state = %d\n", cb->state);
        }
        break;
    }
}

/* 0x020DB23C shares the keys pressed with the parent; only when connected */
s32 WH_StateInStartChildKeyShare(void)
{
    s32 result;

    if (sSysState == WH_SYSSTATE_KEYSHARING) {
        return 1;
    }
    if (sSysState != WH_SYSSTATE_CONNECTED) {
        return 0;
    }
    WH_ChangeSysState(WH_SYSSTATE_KEYSHARING);
    result = WM_StartKeySharing(sKeySetBuffer, DATA_SHARING_PORT);
    if (result == WM_ERRCODE_SUCCESS) {
        return 1;
    }
    WH_SetError(result);
    return 0;
}

/* 0x020DB294 ends that and goes on with the end of the child */
s32 WH_StateInEndChildKeyShare(void)
{
    s32 result;
    EndResult ended;

    if (sSysState != WH_SYSSTATE_KEYSHARING) {
        return 0;
    }
    WH_ChangeSysState(WH_SYSSTATE_BUSY);
    result = WM_EndKeySharing(sKeySetBuffer);
    if (result != WM_ERRCODE_SUCCESS) {
        WH_SetError(result);
        return 0;
    }
    if (WH_StateInEndChildMP() == 0) {
        ended = END_FAILED;
    } else {
        ended = END_STARTED;
    }
    return ended;
}

/* 0x020DB2EC first step of the child's end */
s32 WH_StateInEndChildMP(void)
{
    s32 result;

    WH_ChangeSysState(WH_SYSSTATE_BUSY);
    result = WM_EndMP((void *)WH_StateOutEndChildMP);
    if (result != WM_ERRCODE_OPERATING) {
        WH_SetError(result);
        return 0;
    }
    return 1;
}

/* 0x020DB31C second step: hangs up */
void WH_StateOutEndChildMP(WmCallback *cb)
{
    if (cb->errcode != WM_ERRCODE_SUCCESS) {
        WH_SetError(cb->errcode);
        WH_Finalize();
        return;
    }
    if (WH_StateInEndChild() == 0) {
        WH_ChangeSysState(WH_SYSSTATE_ERROR);
    }
}

/* 0x020DB350 hangs up on the parent */
s32 WH_StateInEndChild(void)
{
    s32 result;

    WH_ChangeSysState(WH_SYSSTATE_BUSY);
    result = WM_Disconnect((void *)WH_StateOutEndChild, 0);
    if (result != WM_ERRCODE_OPERATING) {
        WH_SetError(result);
        WH_Reset();
        return 0;
    }
    return 1;
}

/* 0x020DB388 hung up, back to WH_SYSSTATE_IDLE */
void WH_StateOutEndChild(WmCallback *cb)
{
    if (cb->errcode != WM_ERRCODE_SUCCESS) {
        WH_SetError(cb->errcode);
    } else {
        WH_ChangeSysState(WH_SYSSTATE_IDLE);
    }
}

/* 0x020DB3AC brings the library back to its idle state from any other */
s32 WH_StateInReset(void)
{
    s32 result;

    WH_ChangeSysState(WH_SYSSTATE_BUSY);
    result = WM_Reset((void *)WH_StateOutReset);
    if (result != WM_ERRCODE_OPERATING) {
        WH_SetError(result);
        return 0;
    }
    return 1;
}

/* 0x020DB3DC reset done, WH_SYSSTATE_IDLE */
void WH_StateOutReset(WmCallback *cb)
{
    if (cb->errcode != WM_ERRCODE_SUCCESS) {
        WH_ChangeSysState(WH_SYSSTATE_ERROR);
        WH_SetError(cb->errcode);
        return;
    }
    WH_ChangeSysState(WH_SYSSTATE_IDLE);
}

/* 0x020DB410 the library has ended: WH_SYSSTATE_STOP, or WH_SYSSTATE_FATAL if it failed */
void WH_StateOutEnd(WmCallback *cb)
{
    if (cb->errcode != WM_ERRCODE_SUCCESS) {
        WH_ChangeSysState(WH_SYSSTATE_FATAL);
        return;
    }
    WH_ChangeSysState(WH_SYSSTATE_STOP);
}

/* 0x020DB438 ggid: number of the game; only consoles with the same one find each other */
void WH_SetGgid(u32 ggid)
{
    sParentParam.ggid = ggid;
}

/* 0x020DB448 the connected consoles, one bit each, bit 0 = the parent. A child does not learn of others: it stays 1 */
u16 WH_GetBitmap(void)
{
    return sConnectBitmap;
}

/* 0x020DB458 answers WH_SYSSTATE_ */
s32 WH_GetSystemState(void)
{
    return sSysState;
}

/* 0x020DB468 answers WM_ERRCODE_ or WH_ERRCODE_ */
s32 WH_GetLastError(void)
{
    return sErrCode;
}

/* 0x020DB478 empty. The name is a guess: LocalSession_Update calls it with a WMBssDesc before WH_ChildConnect, and the SDK has a log
 * function of this name there */
void WH_PrintBssDesc(void *bssDesc)
{
}

/* 0x020DB47C measures how busy the allowed channels are; the state is MEASURECHANNEL when it is over */
s32 WH_StartMeasureChannel(void)
{
    u16 macAddress[3];
    s32 result;
    s32 seed;

    OS_GetMacAddress((u8 *)macAddress);
    seed = *(s32 *)0x027ffc3c; /* the system's counter of frames */
    seed = macAddress[0] + seed + macAddress[1] + macAddress[2];
    sRand = seed * RANDOM_FACTOR + RANDOM_ADDEND;
    sChannel = 0;
    sChannelBusyRatio = MORE_THAN_BUSY;
    WH_ChangeSysState(WH_SYSSTATE_BUSY);
    result = WH_StateInMeasureChannel(1);
    if (result == WH_ERRCODE_NOMORE_CHANNEL) {
        WH_SetError(WH_ERRCODE_NOMORE_CHANNEL);
        WH_ChangeSysState(WH_SYSSTATE_ERROR);
        return 0;
    }
    if (result == WM_ERRCODE_OPERATING) {
        return 1;
    }
    WH_SetError(result);
    WH_ChangeSysState(WH_SYSSTATE_ERROR);
    return 0;
}

/* 0x020DB53C measures the next allowed channel, from the given one on. Answers WM_ERRCODE_OPERATING, or
 * WH_ERRCODE_NOMORE_CHANNEL when there is none left */
u16 WH_StateInMeasureChannel(u16 channel)
{
    s32 allowed = WM_GetAllowedChannel();   /* one bit each */

    if (allowed == NO_CHANNEL_INFO) {
        WH_SetError(WM_ERRCODE_ILLEGAL_STATE);
        WH_ChangeSysState(WH_SYSSTATE_ERROR);
        return WM_ERRCODE_ILLEGAL_STATE;
    }
    if (allowed == 0) {
        WH_SetError(WH_ERRCODE_NO_RADIO);
        WH_ChangeSysState(WH_SYSSTATE_ERROR);
        return WH_ERRCODE_NOMORE_CHANNEL;
    }
    while ((allowed & (1 << (channel - 1))) == 0) {
        channel++;
        if (channel > MAX_CHANNEL) {
            return WH_ERRCODE_NOMORE_CHANNEL;
        }
    }
    return WH_MeasureChannel((void *)WH_StateOutMeasureChannel, channel);
}

/* 0x020DB5D8 keeps the least busy channels and goes on to the next one */
void WH_StateOutMeasureChannel(WmMeasureChannelCallback *cb)
{
    s32 result;
    u16 busyRatio;
    u16 channel;

    if (cb->errcode != WM_ERRCODE_SUCCESS) {
        WH_SetError(cb->errcode);
        WH_ChangeSysState(WH_SYSSTATE_ERROR);
        return;
    }
    if (sTrace != 0) {
        sTrace("channel %d bratio = 0x%x\n", cb->channel, cb->ccaBusyRatio);
    }
    busyRatio = cb->ccaBusyRatio;
    channel = cb->channel;
    if (sChannelBusyRatio > busyRatio) {
        sChannelBusyRatio = busyRatio;
        sChannelBitmap = 1 << (channel - 1);
    } else if (sChannelBusyRatio == busyRatio) {
        sChannelBitmap |= 1 << (channel - 1);
    }
    result = WH_StateInMeasureChannel(channel + 1);
    if (result == WH_ERRCODE_NOMORE_CHANNEL) {
        WH_ChangeSysState(WH_SYSSTATE_MEASURECHANNEL);
        return;
    }
    if (result != WM_ERRCODE_OPERATING) {
        WH_ChangeSysState(WH_SYSSTATE_ERROR);
    }
}

/* 0x020DB6A4 measures one channel */
s32 WH_MeasureChannel(void *callback, u16 channel)
{
    return WM_MeasureChannel(callback, MEASURE_MODE, MEASURE_THRESHOLD, channel, MEASURE_TIME);
}

/* 0x020DB6C4 the channel to use. Only in the state MEASURECHANNEL, which it ends */
u16 WH_GetMeasureChannel(void)
{
    if (sSysState != WH_SYSSTATE_MEASURECHANNEL) {
        OS_Terminate();
    }
    WH_ChangeSysState(WH_SYSSTATE_IDLE);
    sChannel = WH_SelectChannel(sChannelBitmap);
    if (sTrace != 0) {
        sTrace("decided channel = %d\n", sChannel);
    }
    return sChannel;
}

/* 0x020DB724 one of the channels of the bitmap at random; 0 = there is none */
s16 WH_SelectChannel(u16 bitmap)
{
    s16 i;
    u16 count;
    s16 last;               /* the last channel of the bitmap */
    s16 j;
    u32 rest;               /* bits not looked at yet */
    u32 pick;               /* so many channels of the bitmap are passed by */
    s32 seed;

    last = 0;
    count = 0;
    for (i = 0; i < MAX_CHANNEL; i++) {
        if (bitmap & (1 << i)) {
            last = i + 1;
            count++;
        }
    }
    if (count <= 1) {
        return last;
    }
    seed = sRand * RANDOM_FACTOR + RANDOM_ADDEND;
    sRand = seed;
    pick = (u32)(count * (seed & 0xff)) << 8 >> 16; /* count * random byte / 256 */
    rest = bitmap;
    for (j = 0; j < MAX_CHANNEL; j++) {
        if (rest & 1) {
            if (pick == 0) {
                return j + 1;
            }
            pick = (u16)(pick - 1);
        }
        rest = (u16)(rest >> 1);
    }
    return 0;
}

/* 0x020DB800 starts the wireless library; the state is IDLE when it is ready */
s32 WH_Initialize(void)
{
    InitResult started;

    sRecvBufferSize = 0;
    sSendBufferSize = 0;
    sUnusedAtStart = 0;
    sMyAid = 0;
    sConnectBitmap = 1;
    sErrCode = WM_ERRCODE_SUCCESS;
    sParentParam.userGameInfo = 0;
    sParentParam.userGameInfoLength = 0;
    MI_CpuFill8(sConnectionSsid, 0, sizeof(sConnectionSsid));
    sJudgeAcceptFunc = 0;
    if (WH_StateInInitialize() == 0) {
        started = INIT_FAILED;
    } else {
        started = INIT_STARTED;
    }
    return started;
}

/* 0x020DB864 WM_SetIndCallback: the library reports something without being asked. Stops the game if the two processors cannot
 * talk to each other any more */
void WH_IndicateHandler(WmCallback *cb)
{
    if (cb->errcode == WM_ERRCODE_FIFO_ERROR) {
        WH_ChangeSysState(WH_SYSSTATE_ERROR);
        OS_Terminate();
    }
}

/* 0x020DB884 starts the wireless library */
s32 WH_StateInInitialize(void)
{
    s32 result;

    WH_ChangeSysState(WH_SYSSTATE_BUSY);
    result = WM_Initialize(sWmBuffer, (void *)WH_StateOutInitialize, 2);
    if (result != WM_ERRCODE_OPERATING) {
        WH_SetError(result);
        WH_ChangeSysState(WH_SYSSTATE_FATAL);
        return 0;
    }
    return 1;
}

/* 0x020DB8C8 sets the function for the library's own reports, then WH_SYSSTATE_IDLE */
void WH_StateOutInitialize(WmCallback *cb)
{
    s32 result;

    if (cb->errcode != WM_ERRCODE_SUCCESS) {
        WH_SetError(cb->errcode);
        WH_ChangeSysState(WH_SYSSTATE_FATAL);
        return;
    }
    result = WM_SetIndCallback((void *)WH_IndicateHandler);
    if (result != WM_ERRCODE_SUCCESS) {
        WH_SetError(result);
        WH_ChangeSysState(WH_SYSSTATE_FATAL);
        return;
    }
    WH_ChangeSysState(WH_SYSSTATE_IDLE);
}

/* 0x020DB918 starts as parent for one child. mode: one of the three WH_CONNECTMODE_ of a parent, tgid: number of this start */
s32 WH_ParentConnect(s32 mode, u16 tgid, u16 channel)
{
    (sSysState == WH_SYSSTATE_IDLE) || (OS_Terminate(), 0);
    sRecvBufferSize = 0x140;
    sSendBufferSize = 0x100;
    if (sTrace != 0) {
        sTrace("recv buffer size = %d\n", sRecvBufferSize);
    }
    if (sTrace != 0) {
        sTrace("send buffer size = %d\n", sSendBufferSize);
    }
    sConnectMode = mode;
    WH_ChangeSysState(WH_SYSSTATE_BUSY);
    sParentParam.tgid = tgid;
    sParentParam.channel = channel;
    sParentParam.beaconPeriod = WM_GetDispersionBeaconPeriod();
    sParentParam.parentMaxSize = PARENT_MAX_SIZE;
    sParentParam.childMaxSize = DATA_SHARING_SIZE;
    sParentParam.maxEntry = 1;
    sParentParam.csFlag = 0;
    sParentParam.multiBootFlag = 0;
    sParentParam.entryFlag = 1;
    sParentParam.ksFlag = (mode == WH_CONNECTMODE_KS_PARENT);
    if (mode == WH_CONNECTMODE_MP_PARENT || mode == WH_CONNECTMODE_KS_PARENT || mode == WH_CONNECTMODE_DS_PARENT) {
        return WH_StateInSetParentParam();
    }
    if (sTrace != 0) {
        sTrace("unknown connect mode %d\n", mode);
    }
    return 0;
}

/* 0x020DBA2C connects as child to a parent that WH_StartScan has found. mode: one of the three WH_CONNECTMODE_ of a child */
s32 WH_ChildConnect(s32 mode, const void *bssDesc)
{
    (sSysState == WH_SYSSTATE_IDLE) || (OS_Terminate(), 0);
    sRecvBufferSize = sizeof(sRecvBuffer);
    sSendBufferSize = 0x80;
    if (sTrace != 0) {
        sTrace("recv buffer size = %d\n", sRecvBufferSize);
    }
    if (sTrace != 0) {
        sTrace("send buffer size = %d\n", sSendBufferSize);
    }
    sConnectMode = mode;
    WH_ChangeSysState(WH_SYSSTATE_BUSY);
    if (mode == WH_CONNECTMODE_MP_CHILD || mode == WH_CONNECTMODE_KS_CHILD || mode == WH_CONNECTMODE_DS_CHILD) {
        MI_CpuCopy8(bssDesc, sBssDesc, BSS_DESC_SIZE);
        DC_FlushRange(sBssDesc, BSS_DESC_SIZE);
        DC_WaitWriteBufferEmpty();
        if (sChildWEPKeyGenerator != 0) {
            return WH_StateInSetChildWEPKey();
        }
        return WH_StateInStartChild();
    }
    if (sTrace != 0) {
        sTrace("unknown connect mode %d\n", mode);
    }
    return 0;
}

/* 0x020DBB2C the data of console aid that the last WH_StepDS has fetched, 0 = none */
u16 *WH_GetSharedDataAdr(u16 aid)
{
    return WM_GetSharedDataAddress(sDataSharingInfo, sDataSet, aid);
}

/* 0x020DBB4C one round of data sharing: hands over data and fetches that of all consoles. Answers 0 if data was not taken. The log
 * text has the older name WH_StepDataSharing */
s32 WH_StepDS(const void *data)
{
    s32 result = WM_StepDataSharing(sDataSharingInfo, data, sDataSet);

    if (result == WM_ERRCODE_NO_CHILD) {
        return 1;
    }
    if (result == WM_ERRCODE_NO_DATASET) {
        if (sTrace != 0) {
            sTrace("WH_StepDataSharing - Warning No DataSet\n");
        }
        WH_SetError(result);
        return 0;
    }
    if (result == WM_ERRCODE_SUCCESS) {
        return 1;
    }
    WH_SetError(result);
    return 0;
}

/* 0x020DBBC8 takes everything down at once; the state is IDLE when it is over */
void WH_Reset(void)
{
    if (sSysState == WH_SYSSTATE_DATASHARING) {
        s32 result = WM_EndDataSharing(sDataSharingInfo);

        if (result != WM_ERRCODE_SUCCESS) {
            WH_SetError(result);
        }
    }
    if (WH_StateInReset() == 0) {
        WH_ChangeSysState(WH_SYSSTATE_FATAL);
    }
}

/* 0x020DBC10 ends what is going on, step by step; the state is IDLE when it is over */
void WH_Finalize(void)
{
    if (sSysState == WH_SYSSTATE_IDLE) {
        if (sTrace != 0) {
            sTrace("already WH_SYSSTATE_IDLE\n");
        }
        return;
    }
    if (sTrace != 0) {
        sTrace("WH_Finalize, state = %d\n", sSysState);
    }
    if (sSysState == WH_SYSSTATE_SCANNING) {
        if (WH_EndScan() == 0) {
            WH_Reset();
        }
        return;
    }
    if (sSysState != WH_SYSSTATE_KEYSHARING && sSysState != WH_SYSSTATE_DATASHARING && sSysState != WH_SYSSTATE_CONNECTED) {
        WH_ChangeSysState(WH_SYSSTATE_BUSY);
        WH_Reset();
        return;
    }
    WH_ChangeSysState(WH_SYSSTATE_BUSY);
    switch (sConnectMode) {
    case WH_CONNECTMODE_KS_CHILD:
        if (WH_StateInEndChildKeyShare() == 0) {
            WH_Reset();
        }
        return;
    case WH_CONNECTMODE_DS_CHILD:
        if (WM_EndDataSharing(sDataSharingInfo) != WM_ERRCODE_SUCCESS) {
            WH_Reset();
            return;
        }
        /* fall through */
    case WH_CONNECTMODE_MP_CHILD:
        if (WH_StateInEndChildMP() == 0) {
            WH_Reset();
        }
        return;
    case WH_CONNECTMODE_KS_PARENT:
        if (WH_StateInEndParentKeyShare() == 0) {
            WH_Reset();
        }
        return;
    case WH_CONNECTMODE_DS_PARENT:
        if (WM_EndDataSharing(sDataSharingInfo) != WM_ERRCODE_SUCCESS) {
            WH_Reset();
            return;
        }
        /* fall through */
    case WH_CONNECTMODE_MP_PARENT:
        if (WH_StateInEndParentMP() == 0) {
            WH_Reset();
        }
        return;
    }
}

/* 0x020DBD54 ends the wireless library, only in the state IDLE; the state is STOP when it is over */
s32 WH_End(void)
{
    if (sSysState != WH_SYSSTATE_IDLE) {
        OS_Terminate();
    }
    WH_ChangeSysState(WH_SYSSTATE_BUSY);
    if (WM_End((void *)WH_StateOutEnd) == WM_ERRCODE_OPERATING) {
        return 1;
    }
    WH_ChangeSysState(WH_SYSSTATE_ERROR);
    return 0;
}
