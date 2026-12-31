/* Merged source file: arm9 0x020DA278-0x020DBDA0, 60 functions, with the file's own variables.
 * The wireless helper of the SDK (wh.c): starts and ends the wireless as parent or child, scans, measures the channels.
 *   .data 0x0212ED18-0x0212F844  .bss 0x021F81E0-0x021FA820
 * Flags: -ipa file -str noreuse (the ROM reaches the variables from the start of the .bss; three texts stand more than once). */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_lib_d.h"
#include "shared/arm9_lib_e.h"
#include "shared/arm9_lib_f.h"
#include "shared/arm9_lib_g.h"
#include "shared/arm9_lib_h.h"

/* ---- what the wireless library hands to the callbacks (names from the SDK) ---- */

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
    u8 attribute;           /* 0x43: bit 0 = entry, bit 1 = download play */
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

/* ---- what this file hands to the wireless library ---- */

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
} WmParentParam;            /* 0x40 */

typedef struct WmScanParam {
    void *scanBuf;
    u16 channel;            /* 0x04 */
    u16 maxChannelTime;     /* 0x06 */
    u16 bssid[3];           /* 0x08 */
    u16 padE[9];
} WmScanParam;              /* 0x20 */

typedef enum { E0, E1 } E294; /* fo157 enum keeps arm order */
typedef enum { B0, B1 } Bv; /* fo156 enum 0/1 local keeps moveq before movne */

/* ---- functions of this file ---- */

const char *func_arm9_020DA278(u32 i);
void func_arm9_020DA294(s32 v);
void func_arm9_020DA2F8(s32 v);
s32 func_arm9_020DA314(void);
void func_arm9_020DA354(WmCallback *p);
s32 func_arm9_020DA3B8(void);
void func_arm9_020DA418(WmCallback *p);
s32 func_arm9_020DA450(void);
void func_arm9_020DA4A8(WmStartParentCallback *p);
s32 func_arm9_020DA630(void);
void func_arm9_020DA6C4(void *arg);
s32 func_arm9_020DA7E8(void);
s32 func_arm9_020DA81C(void);
s32 func_arm9_020DA880(void);
void func_arm9_020DA8B0(WmCallback *p);
s32 func_arm9_020DA900(void);
void func_arm9_020DA928(WmCallback *p);
s32 func_arm9_020DA94C(void (*callback)(void *bssDesc), const u16 *address, u16 channel);
s32 func_arm9_020DA9D0(void);
void func_arm9_020DAAB0(WmStartScanCallback *p);
s32 func_arm9_020DACE0(void);
s32 func_arm9_020DAD14(void);
void func_arm9_020DAD3C(WmCallback *p);
s32 func_arm9_020DADC8(void);
void func_arm9_020DAE28(WmCallback *o);
s32 func_arm9_020DAE80(void);
void func_arm9_020DAF24(WmStartConnectCallback *p);
s32 func_arm9_020DB08C(void);
void func_arm9_020DB0F8(void *arg);
s32 func_arm9_020DB23C(void);
s32 func_arm9_020DB294(void);
s32 func_arm9_020DB2EC(void);
void func_arm9_020DB31C(WmCallback *p);
s32 func_arm9_020DB350(void);
void func_arm9_020DB388(WmCallback *p);
s32 func_arm9_020DB3AC(void);
void func_arm9_020DB3DC(WmCallback *p);
void func_arm9_020DB410(WmCallback *p);
void func_arm9_020DB438(u32 ggid);
u16 func_arm9_020DB448(void);
s32 func_arm9_020DB458(void);
s32 func_arm9_020DB468(void);
void func_arm9_020DB478(void *bssDesc);
s32 func_arm9_020DB47C(void);
u16 func_arm9_020DB53C(u16 a);
void func_arm9_020DB5D8(WmMeasureChannelCallback *o);
s32 func_arm9_020DB6A4(void *callback, u16 channel);
u16 func_arm9_020DB6C4(void);
s16 func_arm9_020DB724(u16 mask);
s32 func_arm9_020DB800(void);
void func_arm9_020DB864(WmCallback *p);
s32 func_arm9_020DB884(void);
void func_arm9_020DB8C8(WmCallback *p);
s32 func_arm9_020DB918(s32 mode, u16 tgid, u16 channel);
s32 func_arm9_020DBA2C(s32 mode, const void *bssDesc);
u16 *func_arm9_020DBB2C(u16 aid);
s32 func_arm9_020DBB4C(const void *data);
void func_arm9_020DBBC8(void);
void func_arm9_020DBC10(void);
s32 func_arm9_020DBD54(void);

/* ---- variables ---- */

static WmParentParam D_021F8280 __attribute__((aligned(32)));
static s32 D_021F81F0 = 0;                          /* state, index into D_0212F2E0 */
static s32 D_021F8218;                              /* mode: 0, 2, 4 = parent, 1, 3, 5 = child */
static s32 D_021F821C;
static s32 (*D_021F8214)(void *callback);           /* 0 = refuse this child */
static u16 D_021F81EA;                              /* own number */
static u16 D_021F81E6;                              /* connected consoles, one bit each */
static s32 D_021F8200;                              /* last error */
static u32 D_021F820C;                              /* random number */
static u16 D_021F81E8;                              /* the measured channel that was chosen */
static u16 D_021F81E2;                              /* how busy they are, percent */
static u16 D_021F81E0;                              /* the least busy channels, one bit each */
static u8 D_021F9920[0xf00] __attribute__((aligned(32)));   /* work of the wireless library */
static u8 D_021F95E0[0x100] __attribute__((aligned(32)));   /* send buffer */
static u8 D_021F96E0[0x240] __attribute__((aligned(32)));   /* receive buffer */
static s32 D_021F8208;                              /* bytes used of D_021F95E0 */
static s32 D_021F8210;                              /* bytes used of D_021F96E0 */
static u16 D_021F82C0[0x60] __attribute__((aligned(32)));   /* WMBssDesc: the parent found */
static WmScanParam D_021F8260 __attribute__((aligned(32)));
static void (*D_021F81F4)(void *bssDesc);           /* called for each parent found */
static u16 D_021F81E4;                              /* channel to scan, 0 = all */
static u16 D_021F81EC;                              /* 1 = connect to the first parent found */
static u8 D_021F95C0[0x18];                         /* SSID */
static s32 D_021F8220 = 0;                          /* 1 = report PictoChat too */
static u16 (*D_021F81FC)(u16 *key, void *param) = NULL;     /* makes the key of a parent, 0 = no key */
static u16 (*D_021F8204)(u16 *key, void *bssDesc) = NULL;   /* makes the key of a child, 0 = no key */
static u16 D_021F8240[10] __attribute__((aligned(32)));     /* WEP key */
static u32 D_021F8DA0[0x208] __attribute__((aligned(32)));  /* WMDataSharingInfo */
static u16 D_021F8380[0x100] __attribute__((aligned(32)));  /* WMDataSet */
static u32 D_021F8580[0x208] __attribute__((aligned(32)));  /* WMKeySetBuf */
static void (*D_021F81F8)(const char *text, ...) = NULL;    /* log */

/* 0x020DA278 */
const char *func_arm9_020DA278(u32 i)
{
/* Names of the error codes. NOBODY READS THIS TABLE, but the ROM holds it here. UNDECIDABLE: its real function; most likely one
 * that the linker dropped (the SDK's WH_GetWMErrCodeName). Static here: coordinator, for this file only. */
static const char *D_0212F308[23] = {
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
/* Names of the state codes of the library. */
static const char *D_0212F364[27] = {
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

    if (i < 0x1b) {
        return D_0212F364[i];
    }
    return "N/A";
}

/* 0x020DA294 */
void func_arm9_020DA294(s32 v)
{
    /* names of the states */
    static const char *D_0212F2E0[10] = {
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

    if (D_021F81F8 != 0) {
        D_021F81F8("%s -> ", D_0212F2E0[D_021F81F0]);
    }
    D_021F81F0 = v;
    if (D_021F81F8 != 0) {
        D_021F81F8("%s\n", D_0212F2E0[v]);
    }
}

/* 0x020DA2F8 */
void func_arm9_020DA2F8(s32 v)
{
    if ((u32)(D_021F81F0 - 9) > 1) {
        D_021F8200 = v;
    }
}

/* 0x020DA314 */
s32 func_arm9_020DA314(void)
{
    s32 r;

    func_arm9_020DA294(3);
    r = sub_02011aa8((void *)func_arm9_020DA354, &D_021F8280);
    if (r != 2) {
        func_arm9_020DA2F8(r);
        func_arm9_020DA294(9);
        return 0;
    }
    return 1;
}

/* 0x020DA354 */
void func_arm9_020DA354(WmCallback *p)
{
    if (p->errcode != 0) {
        func_arm9_020DA2F8(p->errcode);
        func_arm9_020DA294(9);
        return;
    }
    if (D_021F81FC != 0) {
        if (func_arm9_020DA3B8() != 0) return;
        func_arm9_020DA294(9);
    } else {
        if (func_arm9_020DA450() != 0) return;
        func_arm9_020DA294(9);
    }
}

/* 0x020DA3B8 */
s32 func_arm9_020DA3B8(void)
{
    s32 r;
    u16 mode;
    func_arm9_020DA294(3);
    mode = D_021F81FC(D_021F8240, &D_021F8280);
    r = sub_020134bc((void *)func_arm9_020DA418, mode, D_021F8240);
    if (r == 2) {
        return 1;
    }
    func_arm9_020DA2F8(r);
    func_arm9_020DA294(9);
    return 0;
}

/* 0x020DA418 */
void func_arm9_020DA418(WmCallback *p)
{
    if (p->errcode != 0) {
        func_arm9_020DA2F8(p->errcode);
        func_arm9_020DA294(9);
        return;
    }
    if (func_arm9_020DA450() != 0) {
        return;
    }
    func_arm9_020DA294(9);
}

/* 0x020DA450 */
s32 func_arm9_020DA450(void)
{
    s32 r;

    if (D_021F81F0 == 4 || D_021F81F0 == 5 || D_021F81F0 == 6) {
        return 1;
    }
    r = sub_020119d8((void *)func_arm9_020DA4A8);
    if (r != 2) {
        func_arm9_020DA2F8(r);
        return 0;
    }
    D_021F81EA = 0;
    D_021F81E6 = 1;
    return 1;
}

/* 0x020DA4A8 */
void func_arm9_020DA4A8(WmStartParentCallback *p)
{
    u16 m;
    u16 k;
    s32 r;

    m = 1 << p->aid;
    if (p->errcode != 0) {
        func_arm9_020DA2F8(p->errcode);
        func_arm9_020DA294(9);
        return;
    }
    k = p->state;
    switch (k) {
    case 7:
        if (D_021F81F8 != 0) {
            D_021F81F8("StartParent - new child (aid 0x%x) connected\n", p->aid);
        }
        if (D_021F8214 != 0 && D_021F8214(p) == 0) {
            r = sub_020114e4(0, p->aid);
            if (r == 2) {
                return;
            }
            func_arm9_020DA2F8(r);
            func_arm9_020DA294(9);
            return;
        }
        D_021F81E6 = D_021F81E6 | m;
        return;
    case 9:
        if (D_021F81F8 != 0) {
            D_021F81F8("StartParent - child (aid 0x%x) disconnected\n", p->aid);
        }
        D_021F81E6 = D_021F81E6 & ~m;
        return;
    case 0x1a:
        if (D_021F81F8 == 0) {
            return;
        }
        D_021F81F8("StartParent - child (aid 0x%x) disconnected from myself\n", p->aid);
        return;
    case 0:
        if (func_arm9_020DA630() != 0) {
            return;
        }
        func_arm9_020DA294(9);
        return;
    case 2:
        return;
    default:
        if (D_021F81F8 == 0) {
            return;
        }
        D_021F81F8("unknown indicate, state = %d\n", k);
        return;
    }
}

/* 0x020DA630 */
s32 func_arm9_020DA630(void)
{
    s32 r;

    if (!(D_021F81F0 != 4 && D_021F81F0 != 6 && D_021F81F0 != 5)) {
        return 1;
    }
    func_arm9_020DA294(4);
    r = sub_02011fcc((void *)func_arm9_020DA6C4, (u16 *)D_021F96E0, D_021F8210, (u16 *)D_021F95E0, D_021F8208, 1);
    if (r == 2) {
        return 1;
    }
    func_arm9_020DA2F8(r);
    return 0;
}

/* 0x020DA6C4 */
void func_arm9_020DA6C4(void *arg)
{
    WmStartMPCallback *cb = arg;

    if (cb->errcode != 0) {
        func_arm9_020DA2F8(cb->errcode);
        func_arm9_020DA294(9);
        return;
    }
    switch (cb->state) {
    case 10:
        if (D_021F8218 == 2) {
            if (D_021F81F0 == 4) {
                if (func_arm9_020DA7E8() != 0) {
                    return;
                }
                if (D_021F81F8 != NULL) {
                    D_021F81F8("WH_StateInStartParentKeyShare failed\n");
                }
                func_arm9_020DA294(9);
                return;
            }
            if (D_021F81F0 == 6) {
                return;
            }
        } else if (D_021F8218 == 4) {
            /* parent and child 1; named because the ROM loads the 3 before the 13 (allowed,
             * here and in 0x020DB0F8 only) */
            u16 aidBitmap = 3;
            s32 result = sub_02012f44(D_021F8DA0, 13, aidBitmap, 0x70, 1);

            if (result != 0) {
                func_arm9_020DA2F8(result);
                func_arm9_020DA294(9);
                return;
            }
            func_arm9_020DA294(5);
            return;
        }
        func_arm9_020DA294(4);
        return;
    case 11:
        break;
    case 12:
    case 13:
    default:
        if (D_021F81F8 != NULL) {
            D_021F81F8("unknown indicate, state = %d\n", cb->state);
        }
        break;
    }
}

/* 0x020DA7E8 */
s32 func_arm9_020DA7E8(void)
{
    s32 r;

    func_arm9_020DA294(6);
    r = sub_020131cc(D_021F8580, 0xd);
    if (r != 0) {
        func_arm9_020DA2F8(r);
        return 0;
    }
    return 1;
}

/* 0x020DA81C */
s32 func_arm9_020DA81C(void)
{
    s32 r = sub_020131c0(D_021F8580);
    if (r != 0) {
        func_arm9_020DA2F8(r);
        return 0;
    }
    if (func_arm9_020DA880() == 0) {
        if (D_021F81F8 != 0) {
            D_021F81F8("WH_StateInEndParentMP failed\n");
        }
        func_arm9_020DBBC8();
        return 0;
    }
    return 1;
}

/* 0x020DA880 */
s32 func_arm9_020DA880(void)
{
    s32 r;

    func_arm9_020DA294(3);
    r = sub_02011de4((void *)func_arm9_020DA8B0);
    if (r != 2) {
        func_arm9_020DA2F8(r);
        return 0;
    }
    return 1;
}

/* 0x020DA8B0 */
void func_arm9_020DA8B0(WmCallback *p)
{
    if (p->errcode != 0) {
        func_arm9_020DA2F8(p->errcode);
        func_arm9_020DBBC8();
        return;
    }
    if (func_arm9_020DA900() != 0) {
        return;
    }
    if (D_021F81F8 != 0) {
        D_021F81F8("WH_StateInEndParent failed\n");
    }
    func_arm9_020DBBC8();
}

/* 0x020DA900 */
s32 func_arm9_020DA900(void)
{
    s32 r = sub_02011990((void *)func_arm9_020DA928);
    if (r != 2) {
        func_arm9_020DA2F8(r);
        return 0;
    }
    return 1;
}

/* 0x020DA928 */
void func_arm9_020DA928(WmCallback *p)
{
    if (p->errcode != 0) {
        func_arm9_020DA2F8(p->errcode);
    } else {
        func_arm9_020DA294(1);
    }
}

/* 0x020DA94C */
s32 func_arm9_020DA94C(void (*callback)(void *bssDesc), const u16 *address, u16 channel)
{
    (D_021F81F0 == 1) || (sub_02006fdc(), 0);
    func_arm9_020DA294(2);
    D_021F81F4 = callback;
    D_021F81E4 = channel;
    D_021F8260.channel = 0;
    D_021F81EC = 0;
    D_021F8260.bssid[2] = address[2];
    D_021F8260.bssid[1] = address[1];
    D_021F8260.bssid[0] = address[0];
    if (func_arm9_020DA9D0() != 0) {
        return 1;
    }
    func_arm9_020DA294(9);
    return 0;
}

/* 0x020DA9D0 */
s32 func_arm9_020DA9D0(void)
{
    s32 r;

    (D_021F81F0 == 2) || (sub_02006fdc(), 0);
    r = sub_020110c0();
    if (r == 0x8000) {
        func_arm9_020DA2F8(3);
        return 0;
    }
    if (r == 0) {
        func_arm9_020DA2F8(0x16);
        return 0;
    }
    if (D_021F81E4 == 0) {
        for (;;) {
            D_021F8260.channel = D_021F8260.channel + 1;
            if (D_021F8260.channel > 0x10) {
                D_021F8260.channel = 1;
            }
            if ((r & (1 << (D_021F8260.channel - 1))) != 0) {
                break;
            }
        }
    } else {
        D_021F8260.channel = D_021F81E4;
    }
    D_021F8260.maxChannelTime = sub_02010ed0();
    D_021F8260.scanBuf = D_021F82C0;
    r = sub_02011890((void *)func_arm9_020DAAB0, &D_021F8260);
    if (r == 2) {
        return 1;
    }
    func_arm9_020DA2F8(r);
    return 0;
}

/* 0x020DAAB0 */
void func_arm9_020DAAB0(WmStartScanCallback *p)
{
    BOOL ok;

    if (p->errcode != 0) {
        func_arm9_020DA2F8(p->errcode);
        func_arm9_020DA294(9);
        return;
    }
    if (D_021F81F0 != 2) {
        D_021F81EC = 0;
        if (func_arm9_020DAD14() == 0) {
            func_arm9_020DA294(9);
        }
        return;
    }
    switch (p->state) {
    case 3:
        return;
    case 4:
        break;
    case 5:
        if (D_021F81F8 != 0) {
            D_021F81F8("WH_StateOutStartScan : MAC=%02x%02x%02x%02x%02x%02x ", p->macAddress[0], p->macAddress[1],
                       p->macAddress[2], p->macAddress[3], p->macAddress[4], p->macAddress[5]);
        }
        sub_02005cac(D_021F82C0, 0xc0);
        if (D_021F8220 != 0 && sub_02019774(D_021F82C0) != 0) {
            if (D_021F81F8 != 0) {
                D_021F81F8("pictochat parent find\n");
            }
            if (D_021F81F4 != 0) {
                D_021F81F4(D_021F82C0);
            }
        } else {
            ok = 0;
            if (p->gameInfoLength >= 0x10 && p->magicNumber == 1) {
                ok = 1;
            }
            if (ok == 0 || p->ggid != D_021F8280.ggid) {
                if (D_021F81F8 != 0) {
                    D_021F81F8("not my parent ggid \n");
                }
            } else if ((p->attribute & 3) != 1) {
                if (D_021F81F8 != 0) {
                    D_021F81F8("not recieve entry\n");
                }
            } else {
                if (D_021F81F8 != 0) {
                    D_021F81F8("parent find\n");
                }
                if (D_021F81F4 != 0) {
                    D_021F81F4(D_021F82C0);
                }
                if (D_021F81EC != 0) {
                    if (func_arm9_020DAD14() == 0) {
                        func_arm9_020DA294(9);
                    }
                    return;
                }
            }
        }
        break;
    }
    if (func_arm9_020DA9D0() == 0) {
        func_arm9_020DA294(9);
    }
}

/* 0x020DACE0 */
s32 func_arm9_020DACE0(void)
{
    if (D_021F81F0 == 2) {
        D_021F81EC = 0;
        func_arm9_020DA294(3);
        return 1;
    }
    return 0;
}

/* 0x020DAD14 */
s32 func_arm9_020DAD14(void)
{
    s32 r = sub_020116c8((void *)func_arm9_020DAD3C);
    if (r != 2) {
        func_arm9_020DA2F8(r);
        return 0;
    }
    return 1;
}

/* 0x020DAD3C */
void func_arm9_020DAD3C(WmCallback *p)
{
    if (p->errcode != 0) {
        func_arm9_020DA2F8(p->errcode);
        return;
    }
    func_arm9_020DA294(1);
    if (D_021F81EC == 0) {
        return;
    }
    if (D_021F8204 != 0) {
        if (func_arm9_020DADC8() == 0) {
            func_arm9_020DA294(9);
        }
        return;
    }
    if (func_arm9_020DAE80() != 0) {
        return;
    }
    if (D_021F81F8 != 0) {
        D_021F81F8("WH_StateOutEndScan : startchild failed\n");
    }
    func_arm9_020DA294(9);
}

/* 0x020DADC8 */
s32 func_arm9_020DADC8(void)
{
    s32 r;
    u16 mode;
    func_arm9_020DA294(3);
    mode = D_021F8204(D_021F8240, D_021F82C0);
    r = sub_020134bc((void *)func_arm9_020DAE28, mode, D_021F8240);
    if (r == 2) {
        return 1;
    }
    func_arm9_020DA2F8(r);
    func_arm9_020DA294(9);
    return 0;
}

/* 0x020DAE28 */
void func_arm9_020DAE28(WmCallback *o)
{
    if (o->errcode != 0) {
        func_arm9_020DA2F8(o->errcode);
        func_arm9_020DA294(9);
        return;
    }
    if (func_arm9_020DAE80() != 0) {
        return;
    }
    if (D_021F81F8 != 0) {
        D_021F81F8("WH_StateOutSetChildWEPKey : startchild failed\n");
    }
    func_arm9_020DA294(9);
}

/* 0x020DAE80 */
s32 func_arm9_020DAE80(void)
{
    s32 s = D_021F81F0;
    if (!(s != 4 && s != 6 && s != 5)) {
        if (D_021F81F8 != 0) {
            D_021F81F8("WH_StateInStartChild : already connected?\n");
        }
        return 1;
    }
    func_arm9_020DA294(3);
    s = sub_020115ec((void *)func_arm9_020DAF24, D_021F82C0, D_021F95C0, 1, D_021F8204 != 0);
    if (s == 2) {
        return 1;
    }
    func_arm9_020DA2F8(s);
    return 0;
}

/* 0x020DAF24 */
void func_arm9_020DAF24(WmStartConnectCallback *p)
{
    s32 s;
    const char *name;

    if (p->errcode != 0) {
        func_arm9_020DA2F8(p->errcode);
        s = p->errcode;
        if (s == 0xc) {
            func_arm9_020DA294(9);
            return;
        }
        if (s == 0xb) {
            func_arm9_020DA294(9);
            return;
        }
        if (s == 1) {
            func_arm9_020DA294(8);
            return;
        }
        func_arm9_020DA294(9);
        return;
    }
    s = p->state;
    if (s == 8) {
        return;
    }
    if (s == 7) {
        if (D_021F81F8 != 0) {
            D_021F81F8("Connect to Parent\n");
        }
        func_arm9_020DA294(4);
        if (func_arm9_020DB08C() == 0) {
            if (D_021F81F8 != 0) {
                D_021F81F8("WH_StateInStartChildMP failed\n");
            }
            func_arm9_020DA294(3);
            return;
        }
        D_021F81EA = p->aid;
        return;
    }
    if (s == 6) {
        return;
    }
    if (s == 9) {
        if (D_021F81F8 != 0) {
            D_021F81F8("Disconnected from Parent\n");
        }
        func_arm9_020DA2F8(0x14);
        func_arm9_020DA294(9);
        return;
    }
    if (s == 0x1a) {
        return;
    }
    if (D_021F81F8 != 0) {
        name = func_arm9_020DA278(s);
        D_021F81F8("unknown state %d, %s\n", p->state, name);
    }
    func_arm9_020DA294(9);
}

/* 0x020DB08C */
s32 func_arm9_020DB08C(void)
{
    s32 r = sub_02011fcc((void *)func_arm9_020DB0F8, (u16 *)D_021F96E0, D_021F8210, (u16 *)D_021F95E0, D_021F8208, 1);
    if (r == 2) return 1;
    func_arm9_020DA2F8(r);
    return 0;
}

/* 0x020DB0F8 */
void func_arm9_020DB0F8(void *arg)
{
    WmStartMPCallback *cb = arg;

    if (cb->errcode != 0) {
        if (cb->errcode == 15 || cb->errcode == 9 || cb->errcode == 13) {
            return;
        }
        func_arm9_020DA2F8(cb->errcode);
        func_arm9_020DA294(9);
        return;
    }
    switch (cb->state) {
    case 10:
        if (D_021F8218 == 3) {
            if (D_021F81F0 == 6) {
                return;
            }
            if (D_021F81F0 == 4) {
                if (func_arm9_020DB23C() != 0) {
                    return;
                }
                if (D_021F81F8 != NULL) {
                    D_021F81F8("WH_StateInStartChildKeyShare failed\n");
                }
                func_arm9_020DBC10();
                return;
            }
        } else if (D_021F8218 == 5) {
            /* parent and child 1; named because the ROM loads the 3 before the 13 (allowed,
             * here and in 0x020DA6C4 only) */
            u16 aidBitmap = 3;
            s32 result = sub_02012f44(D_021F8DA0, 13, aidBitmap, 0x70, 1);

            if (result != 0) {
                func_arm9_020DA2F8(result);
                func_arm9_020DBC10();
                return;
            }
            if (D_021F81F8 != NULL) {
                D_021F81F8("WH_StateOutStartChildMP : WM_StartDataSharing OK\n");
            }
            func_arm9_020DA294(5);
            return;
        }
        func_arm9_020DA294(4);
        return;
    case 12:
        break;
    case 13:
        break;
    case 11:
    default:
        if (D_021F81F8 != NULL) {
            D_021F81F8("unknown indicate, state = %d\n", cb->state);
        }
        break;
    }
}

/* 0x020DB23C */
s32 func_arm9_020DB23C(void)
{
    s32 r;
    if (D_021F81F0 == 6) {
        return 1;
    }
    if (D_021F81F0 != 4) {
        return 0;
    }
    func_arm9_020DA294(6);
    r = sub_020131cc(D_021F8580, 0xd);
    if (r == 0) {
        return 1;
    }
    func_arm9_020DA2F8(r);
    return 0;
}

/* 0x020DB294 */
s32 func_arm9_020DB294(void)
{
    s32 r;
    E294 v;
    if (D_021F81F0 != 6) {
        return 0;
    }
    func_arm9_020DA294(3);
    r = sub_020131c0(D_021F8580);
    if (r != 0) {
        func_arm9_020DA2F8(r);
        return 0;
    }
    if (func_arm9_020DB2EC() == 0) v = E0; else v = E1;
    return v;
}

/* 0x020DB2EC */
s32 func_arm9_020DB2EC(void)
{
    s32 r;

    func_arm9_020DA294(3);
    r = sub_02011de4((void *)func_arm9_020DB31C);
    if (r != 2) {
        func_arm9_020DA2F8(r);
        return 0;
    }
    return 1;
}

/* 0x020DB31C */
void func_arm9_020DB31C(WmCallback *p)
{
    if (p->errcode != 0) {
        func_arm9_020DA2F8(p->errcode);
        func_arm9_020DBC10();
        return;
    }
    if (func_arm9_020DB350() != 0) {
        return;
    }
    func_arm9_020DA294(9);
}

/* 0x020DB350 */
s32 func_arm9_020DB350(void)
{
    s32 r;

    func_arm9_020DA294(3);
    r = sub_020114e4((void *)func_arm9_020DB388, 0);
    if (r != 2) {
        func_arm9_020DA2F8(r);
        func_arm9_020DBBC8();
        return 0;
    }
    return 1;
}

/* 0x020DB388 */
void func_arm9_020DB388(WmCallback *p)
{
    if (p->errcode != 0) {
        func_arm9_020DA2F8(p->errcode);
    } else {
        func_arm9_020DA294(1);
    }
}

/* 0x020DB3AC */
s32 func_arm9_020DB3AC(void)
{
    s32 r;

    func_arm9_020DA294(3);
    r = sub_02011bf8((void *)func_arm9_020DB3DC);
    if (r != 2) {
        func_arm9_020DA2F8(r);
        return 0;
    }
    return 1;
}

/* 0x020DB3DC */
void func_arm9_020DB3DC(WmCallback *p)
{
    if (p->errcode != 0) {
        func_arm9_020DA294(9);
        func_arm9_020DA2F8(p->errcode);
        return;
    }
    func_arm9_020DA294(1);
}

/* 0x020DB410 */
void func_arm9_020DB410(WmCallback *p)
{
    if (p->errcode != 0) {
        func_arm9_020DA294(10);
        return;
    }
    func_arm9_020DA294(0);
}

/* 0x020DB438 */
void func_arm9_020DB438(u32 ggid)
{
    D_021F8280.ggid = ggid;
}

/* 0x020DB448 */
u16 func_arm9_020DB448(void)
{
    return D_021F81E6;
}

/* 0x020DB458 */
s32 func_arm9_020DB458(void)
{
    return D_021F81F0;
}

/* 0x020DB468 */
s32 func_arm9_020DB468(void)
{
    return D_021F8200;
}

/* 0x020DB478 */
void func_arm9_020DB478(void *bssDesc) {}

/* 0x020DB47C */
s32 func_arm9_020DB47C(void)
{
    u16 t[3];
    s32 r;
    s32 s;
    sub_02006e00((u8 *)t);
    s = *(s32 *)0x027ffc3c;
    s = t[0] + s + t[1] + t[2];
    D_021F820C = s * 0x10dcd + 0x3039;
    D_021F81E8 = 0;
    D_021F81E2 = 0x65;
    func_arm9_020DA294(3);
    r = func_arm9_020DB53C(1);
    if (r == 0x18) {
        func_arm9_020DA2F8(0x18);
        func_arm9_020DA294(9);
        return 0;
    }
    if (r == 2) {
        return 1;
    }
    func_arm9_020DA2F8(r);
    func_arm9_020DA294(9);
    return 0;
}

/* 0x020DB53C */
u16 func_arm9_020DB53C(u16 a)
{
    s32 m = sub_020110c0();
    if (m == 0x8000) {
        func_arm9_020DA2F8(3);
        func_arm9_020DA294(9);
        return 3;
    }
    if (m == 0) {
        func_arm9_020DA2F8(0x16);
        func_arm9_020DA294(9);
        return 0x18;
    }
    while (!(m & (1 << (a - 1)))) {
        a = a + 1;
        if (a > 0x10) {
            return 0x18;
        }
    }
    return func_arm9_020DB6A4((void *)func_arm9_020DB5D8, a);
}

/* 0x020DB5D8 */
void func_arm9_020DB5D8(WmMeasureChannelCallback *o)
{
    s32 r;
    u16 v;
    u16 k;
    if (o->errcode != 0) {
        func_arm9_020DA2F8(o->errcode);
        func_arm9_020DA294(9);
        return;
    }
    if (D_021F81F8 != 0) {
        D_021F81F8("channel %d bratio = 0x%x\n", o->channel, o->ccaBusyRatio);
    }
    v = o->ccaBusyRatio;
    k = o->channel;
    if (D_021F81E2 > v) {
        D_021F81E2 = v;
        D_021F81E0 = 1 << (k - 1);
    } else if (D_021F81E2 == v) {
        D_021F81E0 |= 1 << (k - 1);
    }
    r = func_arm9_020DB53C(k + 1);
    if (r == 0x18) {
        func_arm9_020DA294(7);
        return;
    }
    if (r == 2) {
        return;
    }
    func_arm9_020DA294(9);
}

/* 0x020DB6A4 */
s32 func_arm9_020DB6A4(void *callback, u16 channel)
{
    return sub_020131f8(callback, 3, 0x11, channel, 0x1e);
}

/* 0x020DB6C4 */
u16 func_arm9_020DB6C4(void)
{
    if (D_021F81F0 != 7) {
        sub_02006fdc();
    }
    func_arm9_020DA294(1);
    D_021F81E8 = func_arm9_020DB724(D_021F81E0);
    if (D_021F81F8 != 0) {
        D_021F81F8("decided channel = %d\n", D_021F81E8);
    }
    return D_021F81E8;
}

/* 0x020DB724 */
s16 func_arm9_020DB724(u16 mask)
{
    s16 i;
    u16 n;
    s16 last;
    s16 j;
    u32 m;
    u32 pick;
    s32 seed;

    last = 0;
    n = last;
    i = n;
    for (; i < 16; i++) {
        if (mask & (1 << i)) {
            last = i + 1;
            n++;
        }
    }
    if (n <= 1) {
        return last;
    }
    seed = D_021F820C * 0x10dcd + 0x3039;
    D_021F820C = seed;
    pick = (u32)(n * (seed & 0xff)) << 8 >> 16;
    j = 0;
    m = mask;
    for (j = 0; j < 16; j++) {
        if (m & 1) {
            if (pick == 0) {
                return j + 1;
            }
            pick = (u16)(pick - 1);
        }
        m = (u16)(m >> 1);
    }
    return 0;
}

/* 0x020DB800 */
s32 func_arm9_020DB800(void)
{
    Bv v;
    D_021F8210 = 0;
    D_021F8208 = 0;
    D_021F821C = 0;
    D_021F81EA = 0;
    D_021F81E6 = 1;
    D_021F8200 = 0;
    D_021F8280.userGameInfo = 0;
    D_021F8280.userGameInfoLength = 0;
    sub_02007528(D_021F95C0, 0, 0x18);
    D_021F8214 = 0;
    if (func_arm9_020DB884() == 0) v = B0; else v = B1;
    return v;
}

/* 0x020DB864 */
void func_arm9_020DB864(WmCallback *p)
{
    if (p->errcode != 8) {
        return;
    }
    func_arm9_020DA294(9);
    sub_02006fdc();
}

/* 0x020DB884 */
s32 func_arm9_020DB884(void)
{
    s32 r;
    func_arm9_020DA294(3);
    r = sub_02011c38(D_021F9920, (void *)func_arm9_020DB8C8, 2);
    if (r != 2) {
        func_arm9_020DA2F8(r);
        func_arm9_020DA294(10);
        return 0;
    }
    return 1;
}

/* 0x020DB8C8 */
void func_arm9_020DB8C8(WmCallback *p)
{
    s32 r;
    if (p->errcode != 0) {
        func_arm9_020DA2F8(p->errcode);
        func_arm9_020DA294(10);
        return;
    }
    r = sub_02011498((void *)func_arm9_020DB864);
    if (r != 0) {
        func_arm9_020DA2F8(r);
        func_arm9_020DA294(10);
        return;
    }
    func_arm9_020DA294(1);
}

/* 0x020DB918 */
s32 func_arm9_020DB918(s32 mode, u16 tgid, u16 channel)
{
    (D_021F81F0 == 1) || (sub_02006fdc(), 0);
    D_021F8210 = 0x140;
    D_021F8208 = 0x100;
    if (D_021F81F8 != 0) {
        D_021F81F8("recv buffer size = %d\n", D_021F8210);
    }
    if (D_021F81F8 != 0) {
        D_021F81F8("send buffer size = %d\n", D_021F8208);
    }
    D_021F8218 = mode;
    func_arm9_020DA294(3);
    D_021F8280.tgid = tgid;
    D_021F8280.channel = channel;
    D_021F8280.beaconPeriod = sub_02010f74();
    D_021F8280.parentMaxSize = 0xe4;
    D_021F8280.childMaxSize = 0x70;
    D_021F8280.maxEntry = 1;
    D_021F8280.csFlag = 0;
    D_021F8280.multiBootFlag = 0;
    D_021F8280.entryFlag = 1;
    D_021F8280.ksFlag = (mode == 2);
    if (mode == 0 || mode == 2 || mode == 4) {
        return func_arm9_020DA314();
    }
    if (D_021F81F8 != 0) {
        D_021F81F8("unknown connect mode %d\n", mode);
    }
    return 0;
}

/* 0x020DBA2C */
s32 func_arm9_020DBA2C(s32 mode, const void *bssDesc)
{
    (D_021F81F0 == 1) || (sub_02006fdc(), 0);
    D_021F8210 = 0x240;
    D_021F8208 = 0x80;
    if (D_021F81F8 != 0) {
        D_021F81F8("recv buffer size = %d\n", D_021F8210);
    }
    if (D_021F81F8 != 0) {
        D_021F81F8("send buffer size = %d\n", D_021F8208);
    }
    D_021F8218 = mode;
    func_arm9_020DA294(3);
    if (mode == 1 || mode == 3 || mode == 5) {
        sub_020075bc(bssDesc, D_021F82C0, 0xc0);
        sub_02005ce4(D_021F82C0, 0xc0);
        sub_02005d08();
        if (D_021F8204 != 0) {
            return func_arm9_020DADC8();
        }
        return func_arm9_020DAE80();
    }
    if (D_021F81F8 != 0) {
        D_021F81F8("unknown connect mode %d\n", mode);
    }
    return 0;
}

/* 0x020DBB2C */
u16 *func_arm9_020DBB2C(u16 aid)
{
    return sub_020124cc(D_021F8DA0, D_021F8380, aid);
}

/* 0x020DBB4C */
s32 func_arm9_020DBB4C(const void *data)
{
    s32 r = sub_02012b70(D_021F8DA0, data, D_021F8380);
    if (r == 7) return 1;
    if (r == 5) {
        if (D_021F81F8 != 0) {
            D_021F81F8("WH_StepDataSharing - Warning No DataSet\n");
        }
        func_arm9_020DA2F8(r);
        return 0;
    }
    if (r == 0) return 1;
    func_arm9_020DA2F8(r);
    return 0;
}

/* 0x020DBBC8 */
void func_arm9_020DBBC8(void)
{
    if (D_021F81F0 == 5) {
        s32 r = sub_02012ef0(D_021F8DA0);
        if (r != 0) {
            func_arm9_020DA2F8(r);
        }
    }
    if (func_arm9_020DB3AC() != 0) {
        return;
    }
    func_arm9_020DA294(10);
}

/* 0x020DBC10 */
void func_arm9_020DBC10(void)
{
    if (D_021F81F0 == 1) {
        if (D_021F81F8 != 0) {
            D_021F81F8("already WH_SYSSTATE_IDLE\n");
        }
        return;
    }
    if (D_021F81F8 != 0) {
        D_021F81F8("WH_Finalize, state = %d\n", D_021F81F0);
    }
    if (D_021F81F0 == 2) {
        if (func_arm9_020DACE0() == 0) {
            func_arm9_020DBBC8();
        }
        return;
    }
    if (D_021F81F0 != 6 && D_021F81F0 != 5 && D_021F81F0 != 4) {
        func_arm9_020DA294(3);
        func_arm9_020DBBC8();
        return;
    }
    func_arm9_020DA294(3);
    switch (D_021F8218) {
    case 3:
        if (func_arm9_020DB294() == 0) {
            func_arm9_020DBBC8();
        }
        return;
    case 5:
        if (sub_02012ef0(D_021F8DA0) != 0) {
            func_arm9_020DBBC8();
            return;
        }
    case 1:
        if (func_arm9_020DB2EC() == 0) {
            func_arm9_020DBBC8();
        }
        return;
    case 2:
        if (func_arm9_020DA81C() == 0) {
            func_arm9_020DBBC8();
        }
        return;
    case 4:
        if (sub_02012ef0(D_021F8DA0) != 0) {
            func_arm9_020DBBC8();
            return;
        }
    case 0:
        if (func_arm9_020DA880() == 0) {
            func_arm9_020DBBC8();
        }
        return;
    default:
        return;
    }
}

/* 0x020DBD54 */
s32 func_arm9_020DBD54(void)
{
    if (D_021F81F0 != 1) {
        sub_02006fdc();
    }
    func_arm9_020DA294(3);
    if (sub_02011bb0((void *)func_arm9_020DB410) == 2) {
        return 1;
    }
    func_arm9_020DA294(9);
    return 0;
}
