/* MBi_ChildCallback (NitroSDK mb_wm_base.c): the multiboot child's callback for the
 * wireless manager's replies. Between sm64ds's MB_WmBase.c (older) and pokebw2's
 * mb_wm.c (newer): no resetting pre-check (RESET / END are cases, MBi_EndCommon
 * inlined), WM_StartScan with a WMScanParam instead of WM_StartScanEx, every parent
 * found is recorded (no GGID filter), MBi_CommEnd's result is dropped. */
#include "types.h"

typedef void (*MBCallbackFunc)(u16 type, void *arg);
typedef void (*WMCallbackFunc)(void *arg);

typedef struct {
    u16 apiid;
    u16 errcode;
} WMCallback;

typedef struct {
    u32 w[0x20];
} GameInfo;

typedef struct {
    u16 apiid;
    u16 errcode;
    u16 wlCmdID;
    u16 wlResult;
    u16 state;              /* 0x08 */
    u8 macAddress[6];       /* 0x0a */
    u16 channel;            /* 0x10 */
    u16 linkLevel;          /* 0x12 */
    u16 ssidLength;         /* 0x14 */
    u16 ssid[16];           /* 0x16 */
    u16 gameInfoLength;     /* 0x36 */
    GameInfo gameInfo;      /* 0x38 */
} WMStartScanCallback;

typedef struct {
    u16 apiid;
    u16 errcode;
    u16 wlCmdID;
    u16 wlResult;
    u16 state;              /* 0x08 */
    u16 aid;                /* 0x0a */
} WMStartConnectCallback;

typedef struct {
    u16 apiid;
    u16 errcode;
    u16 state;
} WMIndCallback;

typedef struct {
    u8 bssDesc[0xc0];
    WMStartScanCallback scan; /* 0xc0 */
    u8 pad[0x180 - 0xc0 - sizeof(WMStartScanCallback)];
} ParentRecord;

typedef struct {
    u8 parentParam[0x40];
    u8 sendBuf[0x400];      /* 0x40 */
    u8 scanBuf[0xc0];       /* 0x440 */
    u8 pad500[4];
    void *recvBuf;          /* 0x504 */
    u8 pad508[4];
    u8 mpBusy;              /* 0x50c */
    u8 mbIsStarted;         /* 0x50d */
    u8 pad50e[10];
    u16 sendBufSize;        /* 0x518 */
    u16 recvBufSize;        /* 0x51a */
    MBCallbackFunc callback; /* 0x51c */
    void *pInfo;            /* 0x520 */
    u8 pad524[2];
    u16 endReq;             /* 0x526 */
    u16 mpStarted;          /* 0x528 */
    u16 child_bitmap;       /* 0x52a */
    u16 contSend;           /* 0x52c */
    u8 pad52e[0x5e0 - 0x52e];
    u16 found_parent_count; /* 0x5e0 */
    u16 my_aid;             /* 0x5e2 */
    int scanning_flag;      /* 0x5e4 */
    int scan_channel_flag;  /* 0x5e8 */
    int last_found_parent_no; /* 0x5ec */
    u8 pad5f0[0x10];
    ParentRecord parent_info[16]; /* 0x600 */
} MBiParam;

typedef struct {
    void *scanBuf;
    u16 channel;
    u16 maxChannelTime;
    u8 bssid[6];
} WMScanParam;

typedef struct {
    u8 pad0[0x1316];
    u16 isMbInitialized;    /* 0x1316 */
} MB_CommWork;

extern MBiParam *data_02133DF8;   /* sWmWork */
extern MB_CommWork *data_02133DFC; /* mbc */
extern WMScanParam data_02133E00; /* sScanParam */
extern u16 data_02133DF0;         /* sDmaNo */
extern u16 data_0211D000;         /* mbi_life_table_no */
extern u16 data_0211CFF8;         /* mbi_life_cam */
extern u16 data_0211CFF4;         /* mbi_life_frame */
extern u16 data_0211CFFC;         /* mbi_life_mp */

#define sWmWork data_02133DF8
#define mbc data_02133DFC
#define sScanParam data_02133E00
#define sDmaNo data_02133DF0

extern void sub_020161A4(u16 apiid, int result); /* MBi_CheckWmErrcode */
extern int sub_02013278(WMCallbackFunc cb, u16 tableNo, u16 camLife, u16 frameLife, u16 mpLife); /* WM_SetLifeTime */
extern int sub_02011890(WMCallbackFunc cb, WMScanParam *param); /* WM_StartScan */
extern int sub_02018088(WMScanParam *param); /* changeScanChannel */
extern int sub_020165F4(void);    /* MBi_CommEnd */
extern void sub_02005CAC(void *p, u32 size); /* DC_InvalidateRange */
extern void sub_020072C0(u32 dmaNo, const void *src, void *dst, u32 size); /* MI_DmaCopy16 */
extern void sub_0200745C(const void *src, void *dst, u32 size); /* MI_CpuCopy16 */
extern int sub_020115EC(WMCallbackFunc cb, void *pInfo, void *ssid, int powerSave, int authMode); /* WM_StartConnect */
extern int sub_020113B8(u16 port, WMCallbackFunc cb, void *arg); /* WM_SetPortCallback */
extern void func_arm9_0201765C(void *arg); /* MBi_ChildPortCallback */
extern int sub_02012038(WMCallbackFunc cb, u16 *recvBuf, u16 recvBufSize, u16 *sendBuf, u16 sendBufSize,
                        u16 mpFreq, u16 defaultRetryCount, u16 minPollBmpMode, u16 singlePacketMode,
                        u16 fixFreqMode, u16 ignoreFatalError); /* WM_StartMPEx */
extern int sub_02018020(void);    /* MBi_IsSendEnabled */
extern int sub_02011BB0(WMCallbackFunc cb); /* WM_End */
extern void sub_02006FDC(void);   /* OS_Terminate */

void func_arm9_02016DC0(void *arg);

static inline void RecordScannedParent(MBiParam *const w, WMStartScanCallback *const cb) {
    ParentRecord *tbl = w->parent_info;
    int i;

    for (i = 0; i < w->found_parent_count; i++) {
        if (cb->macAddress[0] == tbl[i].scan.macAddress[0] && cb->macAddress[1] == tbl[i].scan.macAddress[1] &&
            cb->macAddress[2] == tbl[i].scan.macAddress[2] && cb->macAddress[3] == tbl[i].scan.macAddress[3] &&
            cb->macAddress[4] == tbl[i].scan.macAddress[4] && cb->macAddress[5] == tbl[i].scan.macAddress[5]) {
            tbl[i].scan.gameInfoLength = cb->gameInfoLength;
            tbl[i].scan.gameInfo = cb->gameInfo;
            sub_02005CAC(&w->parent_info[i], 0xc0);
            sub_020072C0(sDmaNo, &w->scanBuf, &w->parent_info[i], 0xc0);
            w->last_found_parent_no = i;
            return;
        }
    }
    if (i < 16) {
        w->found_parent_count = i + 1;
        sub_0200745C(cb, &tbl[i].scan, 0xb8);
        sub_02005CAC(&w->parent_info[i], 0xc0);
        sub_020072C0(sDmaNo, &w->scanBuf, &w->parent_info[i], 0xc0);
        w->last_found_parent_no = i;
    }
}

void func_arm9_02016DC0(void *arg) {
    WMCallback *cb = arg;
    MBiParam *const work = sWmWork;

    switch (cb->apiid) {
    case 0x00: /* WM_APIID_INITIALIZE */
        if (cb->errcode != 0) {
            work->callback(0x100, arg);
            return;
        }
        work->callback(0x15, arg);
        sub_020161A4(0x1d, sub_02013278(func_arm9_02016DC0, data_0211D000, data_0211CFF8, data_0211CFF4,
                                        data_0211CFFC));
        return;
    case 0x1d: /* WM_APIID_SET_LIFETIME */
        if (cb->errcode != 0) {
            work->callback(0x100, arg);
            return;
        }
        sScanParam.scanBuf = &work->scanBuf;
        if (sScanParam.channel == 0) {
            sScanParam.channel = 1;
        }
        if (sScanParam.maxChannelTime == 0) {
            sScanParam.maxChannelTime = 200;
        }
        sScanParam.bssid[0] = 0xff;
        sScanParam.bssid[1] = 0xff;
        sScanParam.bssid[2] = 0xff;
        sScanParam.bssid[3] = 0xff;
        sScanParam.bssid[4] = 0xff;
        sScanParam.bssid[5] = 0xff;
        work->scanning_flag = 1;
        work->scan_channel_flag = 1;
        sub_020161A4(0xa, sub_02011890(func_arm9_02016DC0, &sScanParam));
        return;
    case 0x0a: { /* WM_APIID_START_SCAN */
        WMStartScanCallback *scan = arg;

        if (scan->errcode != 0) {
            work->callback(0x100, arg);
            return;
        }
        switch (scan->state) {
        case 3: /* WM_STATECODE_SCAN_START */
            return;
        case 5: /* WM_STATECODE_PARENT_FOUND */
            RecordScannedParent(work, scan);
            work->callback(4, arg);
            if (!work->scanning_flag) {
                return;
            }
            if (work->scan_channel_flag) {
                if (!sub_02018088(&sScanParam)) {
                    sub_020165F4();
                }
            }
            sub_020161A4(0xa, sub_02011890(func_arm9_02016DC0, &sScanParam));
            return;
        case 4: /* WM_STATECODE_PARENT_NOT_FOUND */
            work->callback(5, arg);
            if (!work->scanning_flag) {
                return;
            }
            if (work->scan_channel_flag) {
                if (!sub_02018088(&sScanParam)) {
                    sub_020165F4();
                }
            }
            sub_020161A4(0xa, sub_02011890(func_arm9_02016DC0, &sScanParam));
            return;
        default:
            work->callback(0x100, arg);
            return;
        }
    }
    case 0x0b: /* WM_APIID_END_SCAN */
        if (cb->errcode != 0) {
            work->callback(0x100, arg);
            return;
        }
        sub_020161A4(0xc, sub_020115EC(func_arm9_02016DC0, work->pInfo, NULL, 1, 0));
        return;
    case 0x0c: { /* WM_APIID_START_CONNECT */
        WMStartConnectCallback *connect = arg;

        if (connect->errcode != 0) {
            work->found_parent_count = 0;
            work->callback(0xb, arg);
            return;
        }
        switch (connect->state) {
        case 6: /* WM_STATECODE_CONNECT_START */
            work->child_bitmap = 0;
            work->mpStarted = 1;
            return;
        case 7: /* WM_STATECODE_CONNECTED */
            work->my_aid = connect->aid;
            work->callback(6, arg);
            work->child_bitmap = 1;
            if (sub_020113B8(1, func_arm9_0201765C, NULL) != 0) {
                return;
            }
            sub_020161A4(0xe, sub_02012038(func_arm9_02016DC0, (u16 *)work->recvBuf, work->recvBufSize,
                                           (u16 *)work->sendBuf, work->sendBufSize, work->contSend ? 0 : 1, 0, 0,
                                           0, 1, 1));
            return;
        case 9: /* WM_STATECODE_DISCONNECTED */
            work->callback(0xa, arg);
            work->child_bitmap = 0;
            work->mpStarted = 0;
            return;
        case 0x1a: /* WM_STATECODE_DISCONNECTED_FROM_MYSELF */
            return;
        default:
            work->callback(0x100, arg);
            return;
        }
    }
    case 0x0e: { /* WM_APIID_START_MP */
        WMIndCallback *mp = arg;

        switch (mp->state) {
        case 0xa: /* WM_STATECODE_MP_START */
            work->mpStarted = 1;
            if (sub_02018020()) {
                work->callback(0x19, NULL);
            }
            return;
        case 0xc: /* WM_STATECODE_MP_IND */
        case 0xd: /* WM_STATECODE_MPACK_IND */
            return;
        default:
            work->callback(0x100, arg);
            return;
        }
    }
    case 0x0f: /* WM_APIID_SET_MP_DATA */
        work->mpBusy = 0;
        if (cb->errcode == 0) {
            work->callback(8, arg);
        } else if (cb->errcode == 9) {
            work->callback(0x29, arg);
        } else {
            work->callback(0x12, arg);
        }
        work->callback(0x19, NULL);
        return;
    case 0x01: /* WM_APIID_RESET */
        if (cb->errcode != 0) {
            work->endReq = 0;
            work->callback(0x100, arg);
            return;
        }
        sWmWork->child_bitmap = 0;
        sWmWork->mpStarted = 0;
        sub_020161A4(2, sub_02011BB0(func_arm9_02016DC0));
        return;
    case 0x02: /* WM_APIID_END */
        if (cb->errcode != 0) {
            work->endReq = 0;
            work->callback(0x100, arg);
            return;
        }
        work->mbIsStarted = 0;
        mbc->isMbInitialized = 0;
        work->callback(0x11, arg);
        return;
    case 0x15: /* WM_APIID_START_KS */
        if (sub_02018020()) {
            work->callback(0x19, NULL);
        }
        return;
    case 0x80: /* WM_APIID_INDICATION */
        switch (((WMIndCallback *)arg)->state) {
        case 0x16: /* WM_STATECODE_FIFO_ERROR */
            sub_02006FDC();
            return;
        case 0x17: /* WM_STATECODE_INFORMATION */
            return;
        }
        return;
    default:
        work->callback(0x100, arg);
        return;
    }
}
