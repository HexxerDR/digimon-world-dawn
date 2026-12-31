/* MBi_ParentCallback (NitroSDK mb_wm_base.c): the multiboot parent's callback for the
 * wireless manager's replies. Older than the pokebw2 reconstruction: no endReq checks in
 * SET_BEACON_IND / START_MP / SET_MP_DATA, MBi_EndCommon inlined into END, and the
 * is_started_ex branch of RESET falls through into END. */
#include "types.h"

typedef void (*MBCallbackFunc)(u16 type, void *arg);
typedef void (*WMCallbackFunc)(void *arg);

typedef struct {
    u16 apiid;
    u16 errcode;
} WMCallback;

typedef struct {
    u16 apiid;
    u16 errcode;
    u16 wlCmdID;
    u16 wlResult;
    u16 state;
    u8 macAddress[6];
    u16 aid;
} WMStartParentCallback;

typedef struct {
    u16 apiid;
    u16 errcode;
    u16 state;
    u8 reserved[2];
    void *recvBuf;
} WMStartMPCallback;

typedef struct {
    u16 apiid;
    u16 errcode;
    u16 state;
} WMIndCallback;

typedef struct {
    u16 apiid;
    u16 errcode;
    u16 wlCmdID;
    u16 wlResult;
    u16 tryBitmap;
    u16 disconnectedBitmap;
} WMDisconnectCallback;

typedef struct {
    u8 parentParam[0x40];
    u8 sendBuf[0x4c4];
    void *recvBuf;          /* 0x504 */
    u8 pad508[4];
    u8 mpBusy;              /* 0x50c */
    u8 mbIsStarted;         /* 0x50d */
    u8 pad50e[10];
    u16 sendBufSize;        /* 0x518 */
    u16 recvBufSize;        /* 0x51a */
    MBCallbackFunc callback; /* 0x51c */
    u8 pad520[6];
    u16 endReq;             /* 0x526 */
    u16 mpStarted;          /* 0x528 */
    u16 child_bitmap;       /* 0x52a */
    u16 contSend;           /* 0x52c */
} MBiParam;

typedef struct {
    u8 pad0[0x1316];
    u16 isMbInitialized;    /* 0x1316 */
    u8 pad1318[4];
    int start_mp_busy;      /* 0x131c */
    int is_started_ex;      /* 0x1320 */
    u8 pad1324[0x14e8 - 0x1324];
    u32 p_comm_state[15];   /* 0x14e8 */
    u8 pad1524[0x74c8 - 0x1524];
    u32 useWvrFlag;         /* 0x74c8 */
} MB_CommWork;

extern MBiParam *data_02133DF8;   /* sWmWork */
extern MB_CommWork *data_02133DFC; /* mbc / pPwork */
extern int data_0211D008;         /* mbi_power_save_mode */

#define sWmWork data_02133DF8
#define mbc data_02133DFC
#define pPwork data_02133DFC

extern void sub_02017FAC(void);   /* MBi_OnInitializeDone */
extern int sub_02011AA8(WMCallbackFunc cb, void *param); /* WM_SetParentParameter */
extern void sub_020161A4(u16 apiid, int result); /* MBi_CheckWmErrcode */
extern int sub_020132E4(WMCallbackFunc cb, u16 flag); /* WM_SetBeaconIndication */
extern int sub_020119E8(WMCallbackFunc cb, int powerSave); /* WMi_StartParentEx */
extern int sub_02012038(WMCallbackFunc cb, u16 *recvBuf, u16 recvBufSize, u16 *sendBuf, u16 sendBufSize,
                        u16 mpFreq, u16 defaultRetryCount, u16 minPollBmpMode, u16 singlePacketMode,
                        u16 fixFreqMode, u16 ignoreFatalError); /* WM_StartMPEx */
extern int sub_02018020(void);    /* MBi_IsSendEnabled */
extern void sub_02006BF4(u32 cycles); /* OS_SpinWaitSysCycles */
extern int sub_02011BB0(WMCallbackFunc cb); /* WM_End */
extern int sub_020113B8(u16 port, WMCallbackFunc cb, void *arg); /* WM_SetPortCallback */
extern int sub_02011498(WMCallbackFunc cb); /* WM_SetIndCallback */
extern void sub_02006FDC(void);   /* OS_Terminate */

void func_arm9_02017734(void *arg);

void func_arm9_02017734(void *arg) {
    WMCallback *cb = arg;

    switch (cb->apiid) {
    case 0x00: /* WM_APIID_INITIALIZE */
        if (cb->errcode != 0) {
            sWmWork->callback(0x100, arg);
            return;
        }
        sub_02017FAC();
        return;
    case 0x1d: /* WM_APIID_SET_LIFETIME */
        if (cb->errcode != 0) {
            sWmWork->callback(0x100, arg);
            return;
        }
        sub_020161A4(7, sub_02011AA8(func_arm9_02017734, &sWmWork->parentParam));
        return;
    case 0x07: /* WM_APIID_SET_P_PARAM */
        sWmWork->callback(0x15, arg);
        sub_020161A4(0x19, sub_020132E4(func_arm9_02017734, 1));
        return;
    case 0x19: /* WM_APIID_SET_BEACON_IND */
        if (cb->errcode != 0) {
            sWmWork->callback(0x100, arg);
            return;
        }
        sub_020161A4(8, sub_020119E8(func_arm9_02017734, data_0211D008));
        return;
    case 0x08: { /* WM_APIID_START_PARENT */
        WMStartParentCallback *parent = arg;

        if (parent->errcode != 0) {
            sWmWork->callback(0x100, arg);
            return;
        }
        switch (parent->state) {
        case 0: /* WM_STATECODE_PARENT_START */
            sWmWork->child_bitmap = 0;
            sWmWork->mpStarted = 0;
            return;
        case 7: /* WM_STATECODE_CONNECTED */
            if (sWmWork->endReq == 1) {
                return;
            }
            sWmWork->child_bitmap |= 1 << parent->aid;
            sWmWork->callback(0, arg);
            if (sWmWork->mpStarted == 0 && mbc->start_mp_busy == 0) {
                BOOL singleMode = TRUE;

                mbc->start_mp_busy = 1;
                if (sWmWork->contSend != 0) {
                    singleMode = FALSE;
                }
                sub_020161A4(0xe, sub_02012038(func_arm9_02017734, (u16 *)sWmWork->recvBuf, sWmWork->recvBufSize,
                                               (u16 *)sWmWork->sendBuf, sWmWork->sendBufSize, singleMode, 0, 0, 0,
                                               1, 1));
                return;
            }
            if (sub_02018020()) {
                sWmWork->callback(0x19, NULL);
            }
            return;
        case 9: /* WM_STATECODE_DISCONNECTED */
            sWmWork->child_bitmap &= ~(1 << parent->aid);
            sWmWork->callback(1, arg);
            return;
        case 2: /* WM_STATECODE_BEACON_SENT */
            if (sWmWork->endReq == 1) {
                return;
            }
            sWmWork->callback(0x1c, arg);
            return;
        case 0x1a: /* WM_STATECODE_DISCONNECTED_FROM_MYSELF */
            return;
        default:
            sWmWork->callback(0x100, arg);
            return;
        }
    }
    case 0x0e: { /* WM_APIID_START_MP */
        WMStartMPCallback *mp = arg;

        mbc->start_mp_busy = 0;
        switch (mp->state) {
        case 0xa: /* WM_STATECODE_MP_START */
            sWmWork->mpStarted = 1;
            sWmWork->callback(0x19, NULL);
            return;
        case 0xb: /* WM_STATECODE_MPEND_IND */
            sWmWork->callback(3, mp->recvBuf);
            return;
        default:
            sWmWork->callback(0x100, arg);
            return;
        }
    }
    case 0x0f: { /* WM_APIID_SET_MP_DATA */
        if (pPwork->useWvrFlag != 0) {
            u32 children = 0;
            u32 i;

            for (i = 0; i < 15; i++) {
                if (pPwork->p_comm_state[i] != 0) {
                    children++;
                    if (children >= 2) {
                        break;
                    }
                }
            }
            if (children == 1) {
                sub_02006BF4(0x32c8);
            }
        }
        sWmWork->mpBusy = 0;
        if (cb->errcode == 0) {
            sWmWork->callback(2, arg);
            sWmWork->callback(0x19, NULL);
        } else if (cb->errcode == 0xa) {
            sWmWork->callback(0x2a, arg);
        } else {
            sWmWork->callback(0x13, arg);
            sWmWork->callback(0x19, NULL);
        }
        return;
    }
    case 0x01: /* WM_APIID_RESET */
        if (mbc->is_started_ex == 0) {
            if (cb->errcode != 0) {
                sWmWork->endReq = 0;
                sWmWork->callback(0x100, arg);
                return;
            }
            sWmWork->child_bitmap = 0;
            sWmWork->mpStarted = 0;
            sub_020161A4(2, sub_02011BB0(func_arm9_02017734));
            return;
        }
        sub_020113B8(1, NULL, NULL);
        sub_02011498(NULL);
        /* fallthrough */
    case 0x02: /* WM_APIID_END */
        if (cb->errcode != 0) {
            sWmWork->endReq = 0;
            sWmWork->callback(0x100, arg);
            return;
        }
        sWmWork->mbIsStarted = 0;
        mbc->isMbInitialized = 0;
        sWmWork->callback(0x11, arg);
        return;
    case 0x0d: /* WM_APIID_DISCONNECT */
        if (cb->errcode == 0) {
            sWmWork->child_bitmap &= ~((WMDisconnectCallback *)arg)->disconnectedBitmap;
        }
        return;
    case 0x80: { /* WM_APIID_INDICATION */
        WMIndCallback *ind = arg;

        switch (ind->state) {
        case 0x10: /* WM_STATECODE_BEACON_RECV */
            sWmWork->callback(0x1d, arg);
            return;
        case 0x11: /* WM_STATECODE_DISASSOCIATE */
            sWmWork->callback(0x1f, arg);
            return;
        case 0x12: /* WM_STATECODE_REASSOCIATE */
            sWmWork->callback(0x20, arg);
            return;
        case 0x13: /* WM_STATECODE_AUTHENTICATE */
            sWmWork->callback(0x21, arg);
            return;
        case 0x16: /* WM_STATECODE_FIFO_ERROR */
            sub_02006FDC();
            return;
        case 0x14: /* WM_STATECODE_PORT_SEND */
        case 0x15: /* WM_STATECODE_PORT_RECV */
        case 0x17: /* WM_STATECODE_INFORMATION */
            break;
        }
        break;
    }
    default:
        sWmWork->callback(0x100, arg);
        return;
    }
}
