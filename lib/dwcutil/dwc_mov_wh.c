/* dwc_mov_wh.c (ov03, 0x02247AA0): the wireless of the parent of a DS Download Play session (dwc_mov_wh.c of Nintendo's DWC utility): it looks for the
 * channel that is least busy, connects, shares data and takes everything down again. The function that starts a step has "In" in the
 * library's name, the one that the wireless calls at its end "Out". Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"
#include "ov03_w5o16.h"

#define WH_NO_RADIO 0x16
#define WH_NO_MORE_CHANNELS 0x18

/* WMCallback, WMMeasureChannelCallback, WMStartMPCallback: only the fields that are known here */
typedef struct {
    u16 apiid;
    u16 errcode;
} Ov03WmCallback;

typedef struct {
    u16 apiid;
    u16 errcode;
    u16 wlCmdIdAndResult[2];
    u16 channel; /* 0x08 */
    u16 busyRatio;
} Ov03MeasureChannelCallback;

typedef struct {
    u16 apiid;
    u16 errcode;
    u16 state;
} Ov03StartMpCallback;

/* 0x02253B88 */
Ov03WhWork *dwc_mov_wh_wh = 0;
void (*wh_trace)(u32 level, const char *format, ...) = 0; /* prints the messages; nothing sets it */

/* 0x02251290 */
const char *statenames[] = {
    "DWCi_MOV_WH_SYSSTATE_STOP",       "DWCi_MOV_WH_SYSSTATE_IDLE",           "DWCi_MOV_WH_SYSSTATE_SCANNING",
    "DWCi_MOV_WH_SYSSTATE_BUSY",       "DWCi_MOV_WH_SYSSTATE_CONNECTED",      "DWCi_MOV_WH_SYSSTATE_DATASHARING",
    "DWCi_MOV_WH_SYSSTATE_KEYSHARING", "DWCi_MOV_WH_SYSSTATE_MEASURECHANNEL", "DWCi_MOV_WH_SYSSTATE_CONNECT_FAIL",
    "DWCi_MOV_WH_SYSSTATE_ERROR",
};

BOOL DWCi_MOV_WH_StateInInitialize(void);
s16 SelectChannel(u16 bitmap);
s32 WHi_MeasureChannel(void *callback, u16 channel);
u16 DWCi_MOV_WH_StateInMeasureChannel(u16 channel);
BOOL DWCi_MOV_WH_StateInReset(void);
BOOL DWCi_MOV_WH_StateInEndChild(void);
BOOL DWCi_MOV_WH_StateInEndChildMP(void);
BOOL DWCi_MOV_WH_StateInEndChildKeyShare(void);
BOOL DWCi_MOV_WH_StateInEndParent(void);
BOOL DWCi_MOV_WH_StateInEndParentMP(void);
BOOL DWCi_MOV_WH_StateInEndParentKeyShare(void);
BOOL DWCi_MOV_WH_StateInStartParentKeyShare(void);
BOOL DWCi_MOV_WH_StateInStartParentMP(void);
BOOL DWCi_MOV_WH_StateInStartParent(void);
BOOL DWCi_MOV_WH_StateInSetParentWEPKey(void);
BOOL DWCi_MOV_WH_StateInSetParentParam(void);
void DWCi_MOV_WH_SetError(s32 error);
void DWCi_MOV_WH_ChangeSysState(s32 state);
/* the wireless calls these */
void DWCi_MOV_WH_StateOutInitialize(void *arg);
void DWCi_MOV_WH_IndicateHandler(void *arg);
void DWCi_MOV_WH_StateOutMeasureChannel(void *arg);
void DWCi_MOV_WH_StateOutEnd(void *arg);
void DWCi_MOV_WH_StateOutReset(void *arg);
void DWCi_MOV_WH_StateOutEndChild(void *arg);
void DWCi_MOV_WH_StateOutEndChildMP(void *arg);
void DWCi_MOV_WH_StateOutEndParent(void *arg);
void DWCi_MOV_WH_StateOutEndParentMP(void *arg);
void DWCi_MOV_WH_StateOutStartParentMP(void *arg);
void DWCi_MOV_WH_StateOutStartParent(void *arg);
void DWCi_MOV_WH_StateOutSetParentWEPKey(void *arg);
void DWCi_MOV_WH_StateOutSetParentParam(void *arg);

/* 0x02248E60 DWCi_MOV_WH_MemInit */
void DWCi_MOV_WH_MemInit(Ov03WhWork *work)
{
    dwc_mov_wh_wh = work;
    dwc_mov_wh_wh->state = OV03_WH_STOP;
    dwc_mov_wh_wh->unusedReceiver = 0;
    dwc_mov_wh_wh->makeWepKey = 0;
    dwc_mov_wh_wh->unusedChildWepKey = 0;
}

/* 0x02248DD8 DWCi_MOV_WH_ChangeSysState */
void DWCi_MOV_WH_ChangeSysState(s32 state)
{
    if (wh_trace != 0) {
        wh_trace(0x8000000, "%s -> ", statenames[dwc_mov_wh_wh->state]);
    }
    dwc_mov_wh_wh->state = state;
    if (wh_trace != 0) {
        wh_trace(0x8000000, "%s\n", statenames[dwc_mov_wh_wh->state]);
    }
}

/* 0x02248DB8 DWCi_MOV_WH_SetError: until the state is ERROR or FATAL */
void DWCi_MOV_WH_SetError(s32 error)
{
    if ((u32)(dwc_mov_wh_wh->state - OV03_WH_ERROR) > 1) {
        dwc_mov_wh_wh->error = error;
    }
}

/* 0x02248D68 DWCi_MOV_WH_StateInSetParentParam */
BOOL DWCi_MOV_WH_StateInSetParentParam(void)
{
    s32 result;

    DWCi_MOV_WH_ChangeSysState(OV03_WH_BUSY);
    result = WM_SetParentParameter(DWCi_MOV_WH_StateOutSetParentParam, &dwc_mov_wh_wh->param);
    if (result != 2) {
        DWCi_MOV_WH_SetError(result);
        DWCi_MOV_WH_ChangeSysState(OV03_WH_ERROR);
        return 0;
    }
    return 1;
}

/* 0x02248CE4 DWCi_MOV_WH_StateOutSetParentParam */
void DWCi_MOV_WH_StateOutSetParentParam(void *arg)
{
    Ov03WmCallback *cb = arg;

    if (cb->errcode != 0) {
        DWCi_MOV_WH_SetError(cb->errcode);
        DWCi_MOV_WH_ChangeSysState(OV03_WH_ERROR);
        return;
    }
    if (dwc_mov_wh_wh->makeWepKey != 0) {
        if (DWCi_MOV_WH_StateInSetParentWEPKey() == 0) {
            DWCi_MOV_WH_ChangeSysState(OV03_WH_ERROR);
        }
        return;
    }
    if (DWCi_MOV_WH_StateInStartParent() == 0) {
        DWCi_MOV_WH_ChangeSysState(OV03_WH_ERROR);
    }
}

/* 0x02248C74 DWCi_MOV_WH_StateInSetParentWEPKey */
BOOL DWCi_MOV_WH_StateInSetParentWEPKey(void)
{
    u16 mode;
    s32 result;

    DWCi_MOV_WH_ChangeSysState(OV03_WH_BUSY);
    mode = dwc_mov_wh_wh->makeWepKey(dwc_mov_wh_wh->wepKey, &dwc_mov_wh_wh->param);
    result = WM_SetWEPKey(DWCi_MOV_WH_StateOutSetParentWEPKey, mode, dwc_mov_wh_wh->wepKey);
    if (result != 2) {
        DWCi_MOV_WH_SetError(result);
        DWCi_MOV_WH_ChangeSysState(OV03_WH_ERROR);
        return 0;
    }
    return 1;
}

/* 0x02248C2C DWCi_MOV_WH_StateOutSetParentWEPKey */
void DWCi_MOV_WH_StateOutSetParentWEPKey(void *arg)
{
    Ov03WmCallback *cb = arg;

    if (cb->errcode != 0) {
        DWCi_MOV_WH_SetError(cb->errcode);
        DWCi_MOV_WH_ChangeSysState(OV03_WH_ERROR);
        return;
    }
    if (DWCi_MOV_WH_StateInStartParent() == 0) {
        DWCi_MOV_WH_ChangeSysState(OV03_WH_ERROR);
    }
}

/* 0x02248BB8 DWCi_MOV_WH_StateInStartParent */
BOOL DWCi_MOV_WH_StateInStartParent(void)
{
    s32 result;

    if (dwc_mov_wh_wh->state == OV03_WH_CONNECTED || dwc_mov_wh_wh->state == OV03_WH_DATASHARING ||
        dwc_mov_wh_wh->state == OV03_WH_KEYSHARING) {
        return 1;
    }
    result = WM_StartParent(DWCi_MOV_WH_StateOutStartParent);
    if (result != 2) {
        DWCi_MOV_WH_SetError(result);
        return 0;
    }
    dwc_mov_wh_wh->aid = 0;
    dwc_mov_wh_wh->bitmap = 1;
    return 1;
}

/* 0x02248A0C DWCi_MOV_WH_StateOutStartParent (public code, no C of ours): who comes and goes */
void DWCi_MOV_WH_StateOutStartParent(void *arg)
{
    Ov03StartParentCallback *cb = arg;
    u16 aid = cb->aid;
    u16 bit = 1 << aid;

    if (cb->errcode != 0) {
        DWCi_MOV_WH_SetError(cb->errcode);
        DWCi_MOV_WH_ChangeSysState(OV03_WH_ERROR);
        return;
    }
    switch (cb->state) {
    case 7: /* WM_STATECODE_CONNECTED */
        if (wh_trace != 0) {
            wh_trace(0x8000000, "StartParent - new child (aid %x) connected\n", aid);
        }
        if (dwc_mov_wh_wh->judgeAccept != 0 && dwc_mov_wh_wh->judgeAccept(cb) == 0) {
            s32 result = WM_Disconnect(0, cb->aid);

            if (result != 2) {
                DWCi_MOV_WH_SetError(result);
                DWCi_MOV_WH_ChangeSysState(OV03_WH_ERROR);
            }
            return;
        }
        dwc_mov_wh_wh->bitmap |= bit;
        return;
    case 9: /* WM_STATECODE_DISCONNECTED */
        if (wh_trace != 0) {
            wh_trace(0x8000000, "StartParent - child (aid %x) disconnected\n", aid);
        }
        dwc_mov_wh_wh->bitmap &= ~bit;
        return;
    case 0: /* WM_STATECODE_PARENT_START */
        if (DWCi_MOV_WH_StateInStartParentMP() == 0) {
            DWCi_MOV_WH_ChangeSysState(OV03_WH_ERROR);
        }
        return;
    case 2: /* WM_STATECODE_BEACON_SENT */
        return;
    }
    if (wh_trace != 0) {
        wh_trace(0x8000000, "unknown indicate, state = %d\n", cb->state);
    }
}

/* 0x0224896C DWCi_MOV_WH_StateInStartParentMP */
BOOL DWCi_MOV_WH_StateInStartParentMP(void)
{
    s32 result;

    if (dwc_mov_wh_wh->state == OV03_WH_CONNECTED || dwc_mov_wh_wh->state == OV03_WH_DATASHARING ||
        dwc_mov_wh_wh->state == OV03_WH_KEYSHARING) {
        return 1;
    }
    DWCi_MOV_WH_ChangeSysState(OV03_WH_CONNECTED);
    result = WM_StartMP(DWCi_MOV_WH_StateOutStartParentMP, dwc_mov_wh_wh->receiveBuffer, dwc_mov_wh_wh->receiveSize, dwc_mov_wh_wh->sendBuffer,
                          dwc_mov_wh_wh->sendSize, 1);
    if (result != 2) {
        DWCi_MOV_WH_SetError(result);
        return 0;
    }
    return 1;
}

/* 0x02248810 DWCi_MOV_WH_StateOutStartParentMP (public code, no C of ours) */
void DWCi_MOV_WH_StateOutStartParentMP(void *arg)
{
    Ov03StartMpCallback *cb = arg;

    if (cb->errcode != 0) {
        DWCi_MOV_WH_SetError(cb->errcode);
        DWCi_MOV_WH_ChangeSysState(OV03_WH_ERROR);
        return;
    }
    switch (cb->state) {
    case 10: /* WM_STATECODE_MP_START */
        if (dwc_mov_wh_wh->mode == OV03_WH_KS_PARENT) {
            if (dwc_mov_wh_wh->state == OV03_WH_CONNECTED) {
                if (DWCi_MOV_WH_StateInStartParentKeyShare()) {
                    return;
                }
                if (wh_trace != 0) {
                    wh_trace(0x8000000, "DWCi_MOV_WH_StateInStartParentKeyShare failed\n");
                }
                DWCi_MOV_WH_ChangeSysState(OV03_WH_ERROR);
                return;
            }
            if (dwc_mov_wh_wh->state == OV03_WH_KEYSHARING) {
                return;
            }
        } else if (dwc_mov_wh_wh->mode == OV03_WH_DS_PARENT) {
            s32 result = WM_StartDataSharing(dwc_mov_wh_wh->dataSharing, 13, 7, 0x44, 1);

            if (result != 0) {
                DWCi_MOV_WH_SetError(result);
                DWCi_MOV_WH_ChangeSysState(OV03_WH_ERROR);
                return;
            }
            DWCi_MOV_WH_ChangeSysState(OV03_WH_DATASHARING);
            return;
        }
        DWCi_MOV_WH_ChangeSysState(OV03_WH_CONNECTED);
        return;
    case 11: /* WM_STATECODE_MPEND_IND */
        break;
    case 12: /* WM_STATECODE_MP_IND */
    case 13: /* WM_STATECODE_MPACK_IND */
    default:
        if (wh_trace != 0) {
            wh_trace(0x8000000, "unknown indicate, state = %d\n", cb->state);
        }
        break;
    }
}

/* 0x022487C8 DWCi_MOV_WH_StateInStartParentKeyShare */
BOOL DWCi_MOV_WH_StateInStartParentKeyShare(void)
{
    s32 result;

    DWCi_MOV_WH_ChangeSysState(OV03_WH_KEYSHARING);
    result = WM_StartKeySharing(dwc_mov_wh_wh->keySharing, 13);
    if (result != 2) {
        DWCi_MOV_WH_SetError(result);
        return 0;
    }
    return 1;
}

/* 0x0224878C DWCi_MOV_WH_StateInEndParentKeyShare */
BOOL DWCi_MOV_WH_StateInEndParentKeyShare(void)
{
    s32 result = WM_EndKeySharing(dwc_mov_wh_wh->keySharing);

    if (result != 2) {
        DWCi_MOV_WH_SetError(result);
        return 0;
    }
    return 1;
}

/* 0x02248750 DWCi_MOV_WH_StateInEndParentMP */
BOOL DWCi_MOV_WH_StateInEndParentMP(void)
{
    s32 result;

    DWCi_MOV_WH_ChangeSysState(OV03_WH_BUSY);
    result = WM_EndMP(DWCi_MOV_WH_StateOutEndParentMP);
    if (result != 2) {
        DWCi_MOV_WH_SetError(result);
        return 0;
    }
    return 1;
}

/* 0x022486EC DWCi_MOV_WH_StateOutEndParentMP */
void DWCi_MOV_WH_StateOutEndParentMP(void *arg)
{
    Ov03WmCallback *cb = arg;

    if (cb->errcode != 0) {
        DWCi_MOV_WH_SetError(cb->errcode);
        DWCi_MOV_WH_Reset();
        return;
    }
    if (DWCi_MOV_WH_StateInEndParent() == 0) {
        if (wh_trace != 0) {
            wh_trace(0x8000000, "DWCi_MOV_WH_StateInEndParent failed\n");
        }
        DWCi_MOV_WH_Reset();
    }
}

/* 0x022486B8 DWCi_MOV_WH_StateInEndParent */
BOOL DWCi_MOV_WH_StateInEndParent(void)
{
    s32 result = WM_EndParent(DWCi_MOV_WH_StateOutEndParent);

    if (result != 2) {
        DWCi_MOV_WH_SetError(result);
        return 0;
    }
    return 1;
}

/* 0x02248688 DWCi_MOV_WH_StateOutEndParent */
void DWCi_MOV_WH_StateOutEndParent(void *arg)
{
    Ov03WmCallback *cb = arg;

    if (cb->errcode != 0) {
        DWCi_MOV_WH_SetError(cb->errcode);
        return;
    }
    DWCi_MOV_WH_ChangeSysState(OV03_WH_IDLE);
}

/* NOT IN THE ROM, RECONSTRUCTED: the linker dropped it, because this game never connects as a child here. Shown by the ROM: its message
 * 0x022513E0 stands between those of 0x022481FC and 0x022486EC, so its last user in the source stood between these two; the two
 * functions that use it today both stand above 0x022486EC. Most likely the child's MP start: the game's own copy of the SDK's helper
 * has the same message there (0x020DB0F8). Nothing else of the body is known, so only the message is written here. */
void DWCi_MOV_WH_StateOutStartChildMP(void *arg)
{
    Ov03StartMpCallback *cb = arg;

    if (wh_trace != 0) {
        wh_trace(0x8000000, "unknown indicate, state = %d\n", cb->state);
    }
}

/* 0x02248628 DWCi_MOV_WH_StateInEndChildKeyShare */
BOOL DWCi_MOV_WH_StateInEndChildKeyShare(void)
{
    s32 result;

    if (dwc_mov_wh_wh->state != OV03_WH_KEYSHARING) {
        return 0;
    }
    DWCi_MOV_WH_ChangeSysState(OV03_WH_BUSY);
    result = WM_EndKeySharing(dwc_mov_wh_wh->keySharing);
    if (result != 2) {
        DWCi_MOV_WH_SetError(result);
        return 0;
    }
    return 1;
}

/* 0x022485EC DWCi_MOV_WH_StateInEndChildMP */
BOOL DWCi_MOV_WH_StateInEndChildMP(void)
{
    s32 result;

    DWCi_MOV_WH_ChangeSysState(OV03_WH_BUSY);
    result = WM_EndMP(DWCi_MOV_WH_StateOutEndChildMP);
    if (result != 2) {
        DWCi_MOV_WH_SetError(result);
        return 0;
    }
    return 1;
}

/* 0x022485A8 DWCi_MOV_WH_StateOutEndChildMP */
void DWCi_MOV_WH_StateOutEndChildMP(void *arg)
{
    Ov03WmCallback *cb = arg;

    if (cb->errcode != 0) {
        DWCi_MOV_WH_SetError(cb->errcode);
        DWCi_MOV_WH_Finalize();
        return;
    }
    if (DWCi_MOV_WH_StateInEndChild() == 0) {
        DWCi_MOV_WH_ChangeSysState(OV03_WH_ERROR);
    }
}

/* 0x02248564 DWCi_MOV_WH_StateInEndChild */
BOOL DWCi_MOV_WH_StateInEndChild(void)
{
    s32 result;

    DWCi_MOV_WH_ChangeSysState(OV03_WH_BUSY);
    result = WM_Disconnect(DWCi_MOV_WH_StateOutEndChild, 0);
    if (result != 2) {
        DWCi_MOV_WH_SetError(result);
        DWCi_MOV_WH_Reset();
        return 0;
    }
    return 1;
}

/* 0x02248534 DWCi_MOV_WH_StateOutEndChild */
void DWCi_MOV_WH_StateOutEndChild(void *arg)
{
    Ov03WmCallback *cb = arg;

    if (cb->errcode != 0) {
        DWCi_MOV_WH_SetError(cb->errcode);
        return;
    }
    DWCi_MOV_WH_ChangeSysState(OV03_WH_IDLE);
}

/* 0x022484F8 DWCi_MOV_WH_StateInReset */
BOOL DWCi_MOV_WH_StateInReset(void)
{
    s32 result;

    DWCi_MOV_WH_ChangeSysState(OV03_WH_BUSY);
    result = WM_Reset(DWCi_MOV_WH_StateOutReset);
    if (result != 2) {
        DWCi_MOV_WH_SetError(result);
        return 0;
    }
    return 1;
}

/* 0x022484C4 DWCi_MOV_WH_StateOutReset */
void DWCi_MOV_WH_StateOutReset(void *arg)
{
    Ov03WmCallback *cb = arg;

    if (cb->errcode != 0) {
        DWCi_MOV_WH_ChangeSysState(OV03_WH_ERROR);
        DWCi_MOV_WH_SetError(cb->errcode);
        return;
    }
    DWCi_MOV_WH_ChangeSysState(OV03_WH_IDLE);
}

/* 0x02248490 DWCi_MOV_WH_StateOutEnd */
void DWCi_MOV_WH_StateOutEnd(void *arg)
{
    Ov03WmCallback *cb = arg;

    if (cb->errcode != 0) {
        DWCi_MOV_WH_ChangeSysState(OV03_WH_FATAL);
        return;
    }
    DWCi_MOV_WH_ChangeSysState(OV03_WH_STOP);
}

/* 0x0224847C DWCi_MOV_WH_SetGgid */
void DWCi_MOV_WH_SetGgid(u32 ggid)
{
    dwc_mov_wh_wh->param.ggid = ggid;
}

/* 0x02248468 DWCi_MOV_WH_GetBitmap */
u16 DWCi_MOV_WH_GetBitmap(void)
{
    return dwc_mov_wh_wh->bitmap;
}

/* 0x02248454 DWCi_MOV_WH_GetSystemState */
s32 DWCi_MOV_WH_GetSystemState(void)
{
    return dwc_mov_wh_wh->state;
}

/* OS_GetVBlankCount (nitro/os): the interrupt counts it up, volatile as in the SDK */
static inline u32 GetVBlankCount(void)
{
    return *(volatile u32 *)0x027FFC3C;
}

/* 0x0224837C DWCi_MOV_WH_StartMeasureChannel */
BOOL DWCi_MOV_WH_StartMeasureChannel(void)
{
    u16 mac[3];
    s32 result;

    OS_GetMacAddress((u8 *)mac);
    dwc_mov_wh_wh->seed = mac[0] + GetVBlankCount() + mac[1] + mac[2];
    dwc_mov_wh_wh->seed = dwc_mov_wh_wh->seed * 0x10dcd + 0x3039;
    dwc_mov_wh_wh->channel = 0;
    dwc_mov_wh_wh->minBusy = 101;
    DWCi_MOV_WH_ChangeSysState(OV03_WH_BUSY);
    result = DWCi_MOV_WH_StateInMeasureChannel(1);
    if (result == WH_NO_MORE_CHANNELS) {
        DWCi_MOV_WH_SetError(WH_NO_MORE_CHANNELS);
        DWCi_MOV_WH_ChangeSysState(OV03_WH_ERROR);
        return 0;
    }
    if (result != 2) {
        DWCi_MOV_WH_SetError(result);
        DWCi_MOV_WH_ChangeSysState(OV03_WH_ERROR);
        return 0;
    }
    return 1;
}

/* 0x022482D8 DWCi_MOV_WH_StateInMeasureChannel: the next channel that is allowed, from the given one on */
u16 DWCi_MOV_WH_StateInMeasureChannel(u16 channel)
{
    u16 allowed = WM_GetAllowedChannel();

    if (allowed == 0x8000) {
        DWCi_MOV_WH_SetError(3);
        DWCi_MOV_WH_ChangeSysState(OV03_WH_ERROR);
        return 3;
    }
    if (allowed == 0) {
        DWCi_MOV_WH_SetError(WH_NO_RADIO);
        DWCi_MOV_WH_ChangeSysState(OV03_WH_ERROR);
        return WH_NO_MORE_CHANNELS;
    }
    if (((1 << (channel - 1)) & allowed) == 0) {
        do {
            channel++;
            if (channel > 16) {
                return WH_NO_MORE_CHANNELS;
            }
        } while (((1 << (channel - 1)) & allowed) == 0);
    }
    return WHi_MeasureChannel(DWCi_MOV_WH_StateOutMeasureChannel, channel);
}

/* 0x022481FC DWCi_MOV_WH_StateOutMeasureChannel: keeps the least busy channels and goes on to the next one */
void DWCi_MOV_WH_StateOutMeasureChannel(void *arg)
{
    Ov03MeasureChannelCallback *cb = arg;
    u16 channel;
    u16 next;

    if (cb->errcode != 0) {
        DWCi_MOV_WH_SetError(cb->errcode);
        DWCi_MOV_WH_ChangeSysState(OV03_WH_ERROR);
        return;
    }
    if (wh_trace != 0) {
        wh_trace(0x8000000, "channel %d bratio = %x\n", cb->channel, cb->busyRatio);
    }
    channel = cb->channel;
    if (dwc_mov_wh_wh->minBusy > cb->busyRatio) {
        dwc_mov_wh_wh->minBusy = cb->busyRatio;
        dwc_mov_wh_wh->bestBitmap = 1 << (channel - 1);
    } else if (dwc_mov_wh_wh->minBusy == cb->busyRatio) {
        dwc_mov_wh_wh->bestBitmap |= 1 << (channel - 1);
    }
    next = DWCi_MOV_WH_StateInMeasureChannel(channel + 1);
    if (next == WH_NO_MORE_CHANNELS) {
        DWCi_MOV_WH_ChangeSysState(OV03_WH_MEASURECHANNEL);
    } else if (next != 2) {
        DWCi_MOV_WH_ChangeSysState(OV03_WH_ERROR);
    }
}

/* 0x022481D4 WHi_MeasureChannel */
s32 WHi_MeasureChannel(void *callback, u16 channel)
{
    return WM_MeasureChannel(callback, 3, 0x11, channel, 30);
}

/* 0x0224814C DWCi_MOV_WH_GetMeasureChannel */
u16 DWCi_MOV_WH_GetMeasureChannel(void)
{
    if (dwc_mov_wh_wh->state != OV03_WH_MEASURECHANNEL) {
        OS_Terminate();
    }
    DWCi_MOV_WH_ChangeSysState(OV03_WH_IDLE);
    dwc_mov_wh_wh->channel = SelectChannel(dwc_mov_wh_wh->bestBitmap);
    if (wh_trace != 0) {
        wh_trace(0x8000000, "decided channel = %d\n", dwc_mov_wh_wh->channel);
    }
    return dwc_mov_wh_wh->channel;
}

/* 0x02248054 SelectChannel: one of the channels of the bitmap */
s16 SelectChannel(u16 bitmap)
{
    s16 i;
    s16 last;
    u16 count;
    s16 j;
    u16 pick;

    last = 0;
    count = 0;
    for (i = 0; i < 16; i++) {
        if (bitmap & (1 << i)) {
            last = i + 1;
            count++;
        }
    }
    if (count <= 1) {
        return last;
    }
    dwc_mov_wh_wh->seed = dwc_mov_wh_wh->seed * 0x10dcd + 0x3039;
    pick = (count * (dwc_mov_wh_wh->seed & 0xff)) >> 8;
    for (j = 0; j < 16; j++) {
        if (bitmap & 1) {
            if (pick == 0) {
                return j + 1;
            }
            pick--;
        }
        bitmap >>= 1;
    }
    return 0;
}

/* 0x02247FD4 DWCi_MOV_WH_Initialize */
BOOL DWCi_MOV_WH_Initialize(void)
{
    dwc_mov_wh_wh->receiveSize = 0;
    dwc_mov_wh_wh->sendSize = 0;
    dwc_mov_wh_wh->unusedFlag = 0;
    dwc_mov_wh_wh->aid = 0;
    dwc_mov_wh_wh->bitmap = 1;
    dwc_mov_wh_wh->error = 0;
    dwc_mov_wh_wh->param.userGameInfo = 0;
    dwc_mov_wh_wh->param.userGameInfoLength = 0;
    dwc_mov_wh_wh->judgeAccept = 0;
    return DWCi_MOV_WH_StateInInitialize() != 0;
}

/* 0x02247FA8 DWCi_MOV_WH_IndicateHandler */
void DWCi_MOV_WH_IndicateHandler(void *arg)
{
    Ov03WmCallback *cb = arg;

    if (cb->errcode == 8) { /* WM_ERRCODE_FIFO_ERROR */
        DWCi_MOV_WH_ChangeSysState(OV03_WH_ERROR);
        OS_Terminate();
    }
}

/* 0x02247F50 DWCi_MOV_WH_StateInInitialize */
BOOL DWCi_MOV_WH_StateInInitialize(void)
{
    s32 result;

    DWCi_MOV_WH_ChangeSysState(OV03_WH_BUSY);
    result = WM_Initialize(dwc_mov_wh_wh->wmBuffer, DWCi_MOV_WH_StateOutInitialize, 2);
    if (result != 2) {
        DWCi_MOV_WH_SetError(result);
        DWCi_MOV_WH_ChangeSysState(OV03_WH_FATAL);
        return 0;
    }
    return 1;
}

/* 0x02247EF0 DWCi_MOV_WH_StateOutInitialize */
void DWCi_MOV_WH_StateOutInitialize(void *arg)
{
    Ov03WmCallback *cb = arg;
    s32 result;

    if (cb->errcode != 0) {
        DWCi_MOV_WH_SetError(cb->errcode);
        DWCi_MOV_WH_ChangeSysState(OV03_WH_FATAL);
        return;
    }
    result = WM_SetIndCallback(DWCi_MOV_WH_IndicateHandler);
    if (result != 0) {
        DWCi_MOV_WH_SetError(result);
        DWCi_MOV_WH_ChangeSysState(OV03_WH_FATAL);
        return;
    }
    DWCi_MOV_WH_ChangeSysState(OV03_WH_IDLE);
}

/* 0x02247D64 DWCi_MOV_WH_ParentConnect (public code, no C of ours) */
BOOL DWCi_MOV_WH_ParentConnect(u16 mode, u16 tgid, u16 channel)
{
    if (dwc_mov_wh_wh->state != OV03_WH_IDLE) {
        OS_Terminate();
    }
    dwc_mov_wh_wh->receiveSize = sizeof(dwc_mov_wh_wh->receiveBuffer);
    dwc_mov_wh_wh->sendSize = sizeof(dwc_mov_wh_wh->sendBuffer);
    if (wh_trace != 0) {
        wh_trace(0x8000000, "recv buffer size = %d\n", dwc_mov_wh_wh->receiveSize);
    }
    if (wh_trace != 0) {
        wh_trace(0x8000000, "send buffer size = %d\n", dwc_mov_wh_wh->sendSize);
    }
    dwc_mov_wh_wh->mode = mode;
    DWCi_MOV_WH_ChangeSysState(OV03_WH_BUSY);
    dwc_mov_wh_wh->param.tgid = tgid;
    dwc_mov_wh_wh->param.channel = channel;
    dwc_mov_wh_wh->param.beaconPeriod = WM_GetDispersionBeaconPeriod();
    dwc_mov_wh_wh->param.parentMaxSize = 0xd0;
    dwc_mov_wh_wh->param.childMaxSize = 0x44;
    dwc_mov_wh_wh->param.maxEntry = 2;
    dwc_mov_wh_wh->param.csFlag = 0;
    dwc_mov_wh_wh->param.multiBootFlag = 0;
    dwc_mov_wh_wh->param.entryFlag = 1;
    dwc_mov_wh_wh->param.ksFlag = mode == OV03_WH_KS_PARENT;
    if (mode == OV03_WH_MP_PARENT || mode == OV03_WH_KS_PARENT || mode == OV03_WH_DS_PARENT) {
        return DWCi_MOV_WH_StateInSetParentParam();
    }
    if (wh_trace != 0) {
        wh_trace(0x8000000, "unknown connect mode %d\n", mode);
    }
    return 0;
}

/* 0x02247D50 DWCi_MOV_WH_SetJudgeAcceptFunc */
void DWCi_MOV_WH_SetJudgeAcceptFunc(Ov03JudgeAcceptFunc func)
{
    dwc_mov_wh_wh->judgeAccept = func;
}

/* 0x02247D24 DWCi_MOV_WH_GetSharedDataAdr */
u16 *DWCi_MOV_WH_GetSharedDataAdr(u16 aid)
{
    return WM_GetSharedDataAddress(dwc_mov_wh_wh->dataSharing, dwc_mov_wh_wh->dataSet, aid);
}

/* 0x02247C74 DWCi_MOV_WH_StepDS */
BOOL DWCi_MOV_WH_StepDS(const void *data)
{
    s32 result = WM_StepDataSharing(dwc_mov_wh_wh->dataSharing, data, dwc_mov_wh_wh->dataSet);

    if (result == 7) { /* WM_ERRCODE_NO_CHILD */
        if (wh_trace != 0) {
            wh_trace(0x8000000, "DWCi_MOV_WH_StepDataSharing - Warning No Child\n");
        }
        return 0;
    }
    if (result == 5) { /* WM_ERRCODE_NO_DATASET */
        if (wh_trace != 0) {
            wh_trace(0x8000000, "DWCi_MOV_WH_StepDataSharing - Warning No DataSet\n");
        }
        DWCi_MOV_WH_SetError(result);
        return 0;
    }
    if (result != 0) {
        DWCi_MOV_WH_SetError(result);
        return 0;
    }
    return 1;
}

/* 0x02247C4C DWCi_MOV_WH_Reset */
void DWCi_MOV_WH_Reset(void)
{
    if (DWCi_MOV_WH_StateInReset() == 0) {
        DWCi_MOV_WH_ChangeSysState(OV03_WH_FATAL);
    }
}

/* 0x02247AFC DWCi_MOV_WH_Finalize (public code, no C of ours) */
void DWCi_MOV_WH_Finalize(void)
{
    if (dwc_mov_wh_wh->state == OV03_WH_IDLE) {
        if (wh_trace != 0) {
            wh_trace(0x8000000, "already DWCi_MOV_WH_SYSSTATE_IDLE\n");
        }
        return;
    }
    if (wh_trace != 0) {
        wh_trace(0x8000000, "DWCi_MOV_WH_Finalize, state = %d\n", dwc_mov_wh_wh->state);
    }
    if (dwc_mov_wh_wh->state != OV03_WH_KEYSHARING && dwc_mov_wh_wh->state != OV03_WH_DATASHARING &&
        dwc_mov_wh_wh->state != OV03_WH_CONNECTED) {
        DWCi_MOV_WH_ChangeSysState(OV03_WH_BUSY);
        DWCi_MOV_WH_Reset();
        return;
    }
    DWCi_MOV_WH_ChangeSysState(OV03_WH_BUSY);
    switch (dwc_mov_wh_wh->mode) {
    case OV03_WH_KS_CHILD:
        if (DWCi_MOV_WH_StateInEndChildKeyShare() == 0) {
            DWCi_MOV_WH_Reset();
        }
        return;
    case OV03_WH_MP_CHILD:
    case OV03_WH_DS_CHILD:
        if (DWCi_MOV_WH_StateInEndChildMP() == 0) {
            DWCi_MOV_WH_Reset();
        }
        return;
    case OV03_WH_KS_PARENT:
        if (DWCi_MOV_WH_StateInEndParentKeyShare() == 0) {
            DWCi_MOV_WH_Reset();
        }
        return;
    case OV03_WH_MP_PARENT:
    case OV03_WH_DS_PARENT:
        if (DWCi_MOV_WH_StateInEndParentMP() == 0) {
            DWCi_MOV_WH_Reset();
        }
        return;
    }
}

/* 0x02247AA0 DWCi_MOV_WH_End */
BOOL DWCi_MOV_WH_End(void)
{
    if (dwc_mov_wh_wh->state != OV03_WH_IDLE) {
        OS_Terminate();
    }
    DWCi_MOV_WH_ChangeSysState(OV03_WH_BUSY);
    if (WM_End(DWCi_MOV_WH_StateOutEnd) != 2) {
        DWCi_MOV_WH_ChangeSysState(OV03_WH_ERROR);
        return 0;
    }
    return 1;
}
