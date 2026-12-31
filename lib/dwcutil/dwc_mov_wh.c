/* ov03_02247aa0: the wireless of the parent of a DS Download Play session (dwc_mov_wh.c of Nintendo's DWC utility): it looks for the
 * channel that is least busy, connects, shares data and takes everything down again. The function that starts a step has "In" in the
 * library's name, the one that the wireless calls at its end "Out". Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_h.h"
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
    u16 unk04[2];
    u16 channel; /* 0x08 */
    u16 busyRatio;
} Ov03MeasureChannelCallback;

typedef struct {
    u16 apiid;
    u16 errcode;
    u16 state;
} Ov03StartMpCallback;

Ov03WhWork *data_02253B88 = 0;
void (*data_02253B84)(u32 level, const char *format, ...) = 0; /* prints the messages; nothing sets it */

const char *data_02251290[] = {
    "DWCi_MOV_WH_SYSSTATE_STOP",       "DWCi_MOV_WH_SYSSTATE_IDLE",           "DWCi_MOV_WH_SYSSTATE_SCANNING",
    "DWCi_MOV_WH_SYSSTATE_BUSY",       "DWCi_MOV_WH_SYSSTATE_CONNECTED",      "DWCi_MOV_WH_SYSSTATE_DATASHARING",
    "DWCi_MOV_WH_SYSSTATE_KEYSHARING", "DWCi_MOV_WH_SYSSTATE_MEASURECHANNEL", "DWCi_MOV_WH_SYSSTATE_CONNECT_FAIL",
    "DWCi_MOV_WH_SYSSTATE_ERROR",
};

BOOL func_ov03_02247F50(void);
s16 func_ov03_02248054(u16 bitmap);
s32 func_ov03_022481D4(void *callback, u16 channel);
u16 func_ov03_022482D8(u16 channel);
BOOL func_ov03_022484F8(void);
BOOL func_ov03_02248564(void);
BOOL func_ov03_022485EC(void);
BOOL func_ov03_02248628(void);
BOOL func_ov03_022486B8(void);
BOOL func_ov03_02248750(void);
BOOL func_ov03_0224878C(void);
BOOL func_ov03_022487C8(void);
BOOL func_ov03_0224896C(void);
BOOL func_ov03_02248BB8(void);
BOOL func_ov03_02248C74(void);
BOOL func_ov03_02248D68(void);
void func_ov03_02248DB8(s32 error);
void func_ov03_02248DD8(s32 state);
/* the wireless calls these */
void func_ov03_02247EF0(void *arg);
void func_ov03_02247FA8(void *arg);
void func_ov03_022481FC(void *arg);
void func_ov03_02248490(void *arg);
void func_ov03_022484C4(void *arg);
void func_ov03_02248534(void *arg);
void func_ov03_022485A8(void *arg);
void func_ov03_02248688(void *arg);
void func_ov03_022486EC(void *arg);
void func_ov03_02248810(void *arg);
void func_ov03_02248A0C(void *arg);
void func_ov03_02248C2C(void *arg);
void func_ov03_02248CE4(void *arg);

/* 0x02248E60 DWCi_MOV_WH_MemInit */
void func_ov03_02248E60(Ov03WhWork *work)
{
    data_02253B88 = work;
    data_02253B88->state = OV03_WH_STOP;
    data_02253B88->unk13A8 = 0;
    data_02253B88->makeWepKey = 0;
    data_02253B88->unk13B0 = 0;
}

/* 0x02248DD8 DWCi_MOV_WH_ChangeSysState */
void func_ov03_02248DD8(s32 state)
{
    if (data_02253B84 != 0) {
        data_02253B84(0x8000000, "%s -> ", data_02251290[data_02253B88->state]);
    }
    data_02253B88->state = state;
    if (data_02253B84 != 0) {
        data_02253B84(0x8000000, "%s\n", data_02251290[data_02253B88->state]);
    }
}

/* 0x02248DB8 DWCi_MOV_WH_SetError: until the state is ERROR or FATAL */
void func_ov03_02248DB8(s32 error)
{
    if ((u32)(data_02253B88->state - OV03_WH_ERROR) > 1) {
        data_02253B88->error = error;
    }
}

/* 0x02248D68 DWCi_MOV_WH_StateInSetParentParam */
BOOL func_ov03_02248D68(void)
{
    s32 result;

    func_ov03_02248DD8(OV03_WH_BUSY);
    result = sub_02011aa8(func_ov03_02248CE4, &data_02253B88->param);
    if (result != 2) {
        func_ov03_02248DB8(result);
        func_ov03_02248DD8(OV03_WH_ERROR);
        return 0;
    }
    return 1;
}

/* 0x02248CE4 DWCi_MOV_WH_StateOutSetParentParam */
void func_ov03_02248CE4(void *arg)
{
    Ov03WmCallback *cb = arg;

    if (cb->errcode != 0) {
        func_ov03_02248DB8(cb->errcode);
        func_ov03_02248DD8(OV03_WH_ERROR);
        return;
    }
    if (data_02253B88->makeWepKey != 0) {
        if (func_ov03_02248C74() == 0) {
            func_ov03_02248DD8(OV03_WH_ERROR);
        }
        return;
    }
    if (func_ov03_02248BB8() == 0) {
        func_ov03_02248DD8(OV03_WH_ERROR);
    }
}

/* 0x02248C74 DWCi_MOV_WH_StateInSetParentWEPKey */
BOOL func_ov03_02248C74(void)
{
    u16 mode;
    s32 result;

    func_ov03_02248DD8(OV03_WH_BUSY);
    mode = data_02253B88->makeWepKey(data_02253B88->wepKey, &data_02253B88->param);
    result = sub_020134bc(func_ov03_02248C2C, mode, data_02253B88->wepKey);
    if (result != 2) {
        func_ov03_02248DB8(result);
        func_ov03_02248DD8(OV03_WH_ERROR);
        return 0;
    }
    return 1;
}

/* 0x02248C2C DWCi_MOV_WH_StateOutSetParentWEPKey */
void func_ov03_02248C2C(void *arg)
{
    Ov03WmCallback *cb = arg;

    if (cb->errcode != 0) {
        func_ov03_02248DB8(cb->errcode);
        func_ov03_02248DD8(OV03_WH_ERROR);
        return;
    }
    if (func_ov03_02248BB8() == 0) {
        func_ov03_02248DD8(OV03_WH_ERROR);
    }
}

/* 0x02248BB8 DWCi_MOV_WH_StateInStartParent */
BOOL func_ov03_02248BB8(void)
{
    s32 result;

    if (data_02253B88->state == OV03_WH_CONNECTED || data_02253B88->state == OV03_WH_DATASHARING ||
        data_02253B88->state == OV03_WH_KEYSHARING) {
        return 1;
    }
    result = sub_020119d8(func_ov03_02248A0C);
    if (result != 2) {
        func_ov03_02248DB8(result);
        return 0;
    }
    data_02253B88->aid = 0;
    data_02253B88->bitmap = 1;
    return 1;
}

/* 0x02248A0C DWCi_MOV_WH_StateOutStartParent (public code, no C of ours): who comes and goes */
void func_ov03_02248A0C(void *arg)
{
    Ov03StartParentCallback *cb = arg;
    u16 aid = cb->aid;
    u16 bit = 1 << aid;

    if (cb->errcode != 0) {
        func_ov03_02248DB8(cb->errcode);
        func_ov03_02248DD8(OV03_WH_ERROR);
        return;
    }
    switch (cb->state) {
    case 7: /* WM_STATECODE_CONNECTED */
        if (data_02253B84 != 0) {
            data_02253B84(0x8000000, "StartParent - new child (aid %x) connected\n", aid);
        }
        if (data_02253B88->judgeAccept != 0 && data_02253B88->judgeAccept(cb) == 0) {
            s32 result = sub_020114e4(0, cb->aid);

            if (result != 2) {
                func_ov03_02248DB8(result);
                func_ov03_02248DD8(OV03_WH_ERROR);
            }
            return;
        }
        data_02253B88->bitmap |= bit;
        return;
    case 9: /* WM_STATECODE_DISCONNECTED */
        if (data_02253B84 != 0) {
            data_02253B84(0x8000000, "StartParent - child (aid %x) disconnected\n", aid);
        }
        data_02253B88->bitmap &= ~bit;
        return;
    case 0: /* WM_STATECODE_PARENT_START */
        if (func_ov03_0224896C() == 0) {
            func_ov03_02248DD8(OV03_WH_ERROR);
        }
        return;
    case 2: /* WM_STATECODE_BEACON_SENT */
        return;
    }
    if (data_02253B84 != 0) {
        data_02253B84(0x8000000, "unknown indicate, state = %d\n", cb->state);
    }
}

/* 0x0224896C DWCi_MOV_WH_StateInStartParentMP */
BOOL func_ov03_0224896C(void)
{
    s32 result;

    if (data_02253B88->state == OV03_WH_CONNECTED || data_02253B88->state == OV03_WH_DATASHARING ||
        data_02253B88->state == OV03_WH_KEYSHARING) {
        return 1;
    }
    func_ov03_02248DD8(OV03_WH_CONNECTED);
    result = sub_02011fcc(func_ov03_02248810, data_02253B88->receiveBuffer, data_02253B88->receiveSize, data_02253B88->sendBuffer,
                          data_02253B88->sendSize, 1);
    if (result != 2) {
        func_ov03_02248DB8(result);
        return 0;
    }
    return 1;
}

/* 0x02248810 DWCi_MOV_WH_StateOutStartParentMP (public code, no C of ours) */
void func_ov03_02248810(void *arg)
{
    Ov03StartMpCallback *cb = arg;

    if (cb->errcode != 0) {
        func_ov03_02248DB8(cb->errcode);
        func_ov03_02248DD8(OV03_WH_ERROR);
        return;
    }
    switch (cb->state) {
    case 10: /* WM_STATECODE_MP_START */
        if (data_02253B88->mode == OV03_WH_KS_PARENT) {
            if (data_02253B88->state == OV03_WH_CONNECTED) {
                if (func_ov03_022487C8()) {
                    return;
                }
                if (data_02253B84 != 0) {
                    data_02253B84(0x8000000, "DWCi_MOV_WH_StateInStartParentKeyShare failed\n");
                }
                func_ov03_02248DD8(OV03_WH_ERROR);
                return;
            }
            if (data_02253B88->state == OV03_WH_KEYSHARING) {
                return;
            }
        } else if (data_02253B88->mode == OV03_WH_DS_PARENT) {
            s32 result = sub_02012f44(data_02253B88->dataSharing, 13, 7, 0x44, 1);

            if (result != 0) {
                func_ov03_02248DB8(result);
                func_ov03_02248DD8(OV03_WH_ERROR);
                return;
            }
            func_ov03_02248DD8(OV03_WH_DATASHARING);
            return;
        }
        func_ov03_02248DD8(OV03_WH_CONNECTED);
        return;
    case 11: /* WM_STATECODE_MPEND_IND */
        break;
    case 12: /* WM_STATECODE_MP_IND */
    case 13: /* WM_STATECODE_MPACK_IND */
    default:
        if (data_02253B84 != 0) {
            data_02253B84(0x8000000, "unknown indicate, state = %d\n", cb->state);
        }
        break;
    }
}

/* 0x022487C8 DWCi_MOV_WH_StateInStartParentKeyShare */
BOOL func_ov03_022487C8(void)
{
    s32 result;

    func_ov03_02248DD8(OV03_WH_KEYSHARING);
    result = sub_020131cc(data_02253B88->keySharing, 13);
    if (result != 2) {
        func_ov03_02248DB8(result);
        return 0;
    }
    return 1;
}

/* 0x0224878C DWCi_MOV_WH_StateInEndParentKeyShare */
BOOL func_ov03_0224878C(void)
{
    s32 result = sub_020131c0(data_02253B88->keySharing);

    if (result != 2) {
        func_ov03_02248DB8(result);
        return 0;
    }
    return 1;
}

/* 0x02248750 DWCi_MOV_WH_StateInEndParentMP */
BOOL func_ov03_02248750(void)
{
    s32 result;

    func_ov03_02248DD8(OV03_WH_BUSY);
    result = sub_02011de4(func_ov03_022486EC);
    if (result != 2) {
        func_ov03_02248DB8(result);
        return 0;
    }
    return 1;
}

/* 0x022486EC DWCi_MOV_WH_StateOutEndParentMP */
void func_ov03_022486EC(void *arg)
{
    Ov03WmCallback *cb = arg;

    if (cb->errcode != 0) {
        func_ov03_02248DB8(cb->errcode);
        func_ov03_02247C4C();
        return;
    }
    if (func_ov03_022486B8() == 0) {
        if (data_02253B84 != 0) {
            data_02253B84(0x8000000, "DWCi_MOV_WH_StateInEndParent failed\n");
        }
        func_ov03_02247C4C();
    }
}

/* 0x022486B8 DWCi_MOV_WH_StateInEndParent */
BOOL func_ov03_022486B8(void)
{
    s32 result = sub_02011990(func_ov03_02248688);

    if (result != 2) {
        func_ov03_02248DB8(result);
        return 0;
    }
    return 1;
}

/* 0x02248688 DWCi_MOV_WH_StateOutEndParent */
void func_ov03_02248688(void *arg)
{
    Ov03WmCallback *cb = arg;

    if (cb->errcode != 0) {
        func_ov03_02248DB8(cb->errcode);
        return;
    }
    func_ov03_02248DD8(OV03_WH_IDLE);
}

/* NOT IN THE ROM, RECONSTRUCTED: the linker dropped it, because this game never connects as a child here. Shown by the ROM: its message
 * 0x022513E0 stands between those of 0x022481FC and 0x022486EC, so its last user in the source stood between these two; the two
 * functions that use it today both stand above 0x022486EC. Most likely the child's MP start: the game's own copy of the SDK's helper
 * has the same message there (0x020DB0F8). Nothing else of the body is known, so only the message is written here. */
void DWCi_MOV_WH_StateOutStartChildMP(void *arg)
{
    Ov03StartMpCallback *cb = arg;

    if (data_02253B84 != 0) {
        data_02253B84(0x8000000, "unknown indicate, state = %d\n", cb->state);
    }
}

/* 0x02248628 DWCi_MOV_WH_StateInEndChildKeyShare */
BOOL func_ov03_02248628(void)
{
    s32 result;

    if (data_02253B88->state != OV03_WH_KEYSHARING) {
        return 0;
    }
    func_ov03_02248DD8(OV03_WH_BUSY);
    result = sub_020131c0(data_02253B88->keySharing);
    if (result != 2) {
        func_ov03_02248DB8(result);
        return 0;
    }
    return 1;
}

/* 0x022485EC DWCi_MOV_WH_StateInEndChildMP */
BOOL func_ov03_022485EC(void)
{
    s32 result;

    func_ov03_02248DD8(OV03_WH_BUSY);
    result = sub_02011de4(func_ov03_022485A8);
    if (result != 2) {
        func_ov03_02248DB8(result);
        return 0;
    }
    return 1;
}

/* 0x022485A8 DWCi_MOV_WH_StateOutEndChildMP */
void func_ov03_022485A8(void *arg)
{
    Ov03WmCallback *cb = arg;

    if (cb->errcode != 0) {
        func_ov03_02248DB8(cb->errcode);
        func_ov03_02247AFC();
        return;
    }
    if (func_ov03_02248564() == 0) {
        func_ov03_02248DD8(OV03_WH_ERROR);
    }
}

/* 0x02248564 DWCi_MOV_WH_StateInEndChild */
BOOL func_ov03_02248564(void)
{
    s32 result;

    func_ov03_02248DD8(OV03_WH_BUSY);
    result = sub_020114e4(func_ov03_02248534, 0);
    if (result != 2) {
        func_ov03_02248DB8(result);
        func_ov03_02247C4C();
        return 0;
    }
    return 1;
}

/* 0x02248534 DWCi_MOV_WH_StateOutEndChild */
void func_ov03_02248534(void *arg)
{
    Ov03WmCallback *cb = arg;

    if (cb->errcode != 0) {
        func_ov03_02248DB8(cb->errcode);
        return;
    }
    func_ov03_02248DD8(OV03_WH_IDLE);
}

/* 0x022484F8 DWCi_MOV_WH_StateInReset */
BOOL func_ov03_022484F8(void)
{
    s32 result;

    func_ov03_02248DD8(OV03_WH_BUSY);
    result = sub_02011bf8(func_ov03_022484C4);
    if (result != 2) {
        func_ov03_02248DB8(result);
        return 0;
    }
    return 1;
}

/* 0x022484C4 DWCi_MOV_WH_StateOutReset */
void func_ov03_022484C4(void *arg)
{
    Ov03WmCallback *cb = arg;

    if (cb->errcode != 0) {
        func_ov03_02248DD8(OV03_WH_ERROR);
        func_ov03_02248DB8(cb->errcode);
        return;
    }
    func_ov03_02248DD8(OV03_WH_IDLE);
}

/* 0x02248490 DWCi_MOV_WH_StateOutEnd */
void func_ov03_02248490(void *arg)
{
    Ov03WmCallback *cb = arg;

    if (cb->errcode != 0) {
        func_ov03_02248DD8(OV03_WH_FATAL);
        return;
    }
    func_ov03_02248DD8(OV03_WH_STOP);
}

/* 0x0224847C DWCi_MOV_WH_SetGgid */
void func_ov03_0224847C(u32 ggid)
{
    data_02253B88->param.ggid = ggid;
}

/* 0x02248468 DWCi_MOV_WH_GetBitmap */
u16 func_ov03_02248468(void)
{
    return data_02253B88->bitmap;
}

/* 0x02248454 DWCi_MOV_WH_GetSystemState */
s32 func_ov03_02248454(void)
{
    return data_02253B88->state;
}

/* OS_GetVBlankCount (nitro/os): the interrupt counts it up, volatile as in the SDK */
static inline u32 GetVBlankCount(void)
{
    return *(volatile u32 *)0x027FFC3C;
}

/* 0x0224837C DWCi_MOV_WH_StartMeasureChannel */
BOOL func_ov03_0224837C(void)
{
    u16 mac[3];
    s32 result;

    sub_02006e00((u8 *)mac);
    data_02253B88->seed = mac[0] + GetVBlankCount() + mac[1] + mac[2];
    data_02253B88->seed = data_02253B88->seed * 0x10dcd + 0x3039;
    data_02253B88->channel = 0;
    data_02253B88->minBusy = 101;
    func_ov03_02248DD8(OV03_WH_BUSY);
    result = func_ov03_022482D8(1);
    if (result == WH_NO_MORE_CHANNELS) {
        func_ov03_02248DB8(WH_NO_MORE_CHANNELS);
        func_ov03_02248DD8(OV03_WH_ERROR);
        return 0;
    }
    if (result != 2) {
        func_ov03_02248DB8(result);
        func_ov03_02248DD8(OV03_WH_ERROR);
        return 0;
    }
    return 1;
}

/* 0x022482D8 DWCi_MOV_WH_StateInMeasureChannel: the next channel that is allowed, from the given one on */
u16 func_ov03_022482D8(u16 channel)
{
    u16 allowed = sub_020110c0();

    if (allowed == 0x8000) {
        func_ov03_02248DB8(3);
        func_ov03_02248DD8(OV03_WH_ERROR);
        return 3;
    }
    if (allowed == 0) {
        func_ov03_02248DB8(WH_NO_RADIO);
        func_ov03_02248DD8(OV03_WH_ERROR);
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
    return func_ov03_022481D4(func_ov03_022481FC, channel);
}

/* 0x022481FC DWCi_MOV_WH_StateOutMeasureChannel: keeps the least busy channels and goes on to the next one */
void func_ov03_022481FC(void *arg)
{
    Ov03MeasureChannelCallback *cb = arg;
    u16 channel;
    u16 next;

    if (cb->errcode != 0) {
        func_ov03_02248DB8(cb->errcode);
        func_ov03_02248DD8(OV03_WH_ERROR);
        return;
    }
    if (data_02253B84 != 0) {
        data_02253B84(0x8000000, "channel %d bratio = %x\n", cb->channel, cb->busyRatio);
    }
    channel = cb->channel;
    if (data_02253B88->minBusy > cb->busyRatio) {
        data_02253B88->minBusy = cb->busyRatio;
        data_02253B88->bestBitmap = 1 << (channel - 1);
    } else if (data_02253B88->minBusy == cb->busyRatio) {
        data_02253B88->bestBitmap |= 1 << (channel - 1);
    }
    next = func_ov03_022482D8(channel + 1);
    if (next == WH_NO_MORE_CHANNELS) {
        func_ov03_02248DD8(OV03_WH_MEASURECHANNEL);
    } else if (next != 2) {
        func_ov03_02248DD8(OV03_WH_ERROR);
    }
}

/* 0x022481D4 WHi_MeasureChannel */
s32 func_ov03_022481D4(void *callback, u16 channel)
{
    return sub_020131f8(callback, 3, 0x11, channel, 30);
}

/* 0x0224814C DWCi_MOV_WH_GetMeasureChannel */
u16 func_ov03_0224814C(void)
{
    if (data_02253B88->state != OV03_WH_MEASURECHANNEL) {
        sub_02006fdc();
    }
    func_ov03_02248DD8(OV03_WH_IDLE);
    data_02253B88->channel = func_ov03_02248054(data_02253B88->bestBitmap);
    if (data_02253B84 != 0) {
        data_02253B84(0x8000000, "decided channel = %d\n", data_02253B88->channel);
    }
    return data_02253B88->channel;
}

/* 0x02248054 SelectChannel: one of the channels of the bitmap */
s16 func_ov03_02248054(u16 bitmap)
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
    data_02253B88->seed = data_02253B88->seed * 0x10dcd + 0x3039;
    pick = (count * (data_02253B88->seed & 0xff)) >> 8;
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
BOOL func_ov03_02247FD4(void)
{
    data_02253B88->receiveSize = 0;
    data_02253B88->sendSize = 0;
    data_02253B88->unk48 = 0;
    data_02253B88->aid = 0;
    data_02253B88->bitmap = 1;
    data_02253B88->error = 0;
    data_02253B88->param.userGameInfo = 0;
    data_02253B88->param.userGameInfoLength = 0;
    data_02253B88->judgeAccept = 0;
    return func_ov03_02247F50() != 0;
}

/* 0x02247FA8 DWCi_MOV_WH_IndicateHandler */
void func_ov03_02247FA8(void *arg)
{
    Ov03WmCallback *cb = arg;

    if (cb->errcode == 8) { /* WM_ERRCODE_FIFO_ERROR */
        func_ov03_02248DD8(OV03_WH_ERROR);
        sub_02006fdc();
    }
}

/* 0x02247F50 DWCi_MOV_WH_StateInInitialize */
BOOL func_ov03_02247F50(void)
{
    s32 result;

    func_ov03_02248DD8(OV03_WH_BUSY);
    result = sub_02011c38(data_02253B88->wmBuffer, func_ov03_02247EF0, 2);
    if (result != 2) {
        func_ov03_02248DB8(result);
        func_ov03_02248DD8(OV03_WH_FATAL);
        return 0;
    }
    return 1;
}

/* 0x02247EF0 DWCi_MOV_WH_StateOutInitialize */
void func_ov03_02247EF0(void *arg)
{
    Ov03WmCallback *cb = arg;
    s32 result;

    if (cb->errcode != 0) {
        func_ov03_02248DB8(cb->errcode);
        func_ov03_02248DD8(OV03_WH_FATAL);
        return;
    }
    result = sub_02011498(func_ov03_02247FA8);
    if (result != 0) {
        func_ov03_02248DB8(result);
        func_ov03_02248DD8(OV03_WH_FATAL);
        return;
    }
    func_ov03_02248DD8(OV03_WH_IDLE);
}

/* 0x02247D64 DWCi_MOV_WH_ParentConnect (public code, no C of ours) */
BOOL func_ov03_02247D64(u16 mode, u16 tgid, u16 channel)
{
    if (data_02253B88->state != OV03_WH_IDLE) {
        sub_02006fdc();
    }
    data_02253B88->receiveSize = sizeof(data_02253B88->receiveBuffer);
    data_02253B88->sendSize = sizeof(data_02253B88->sendBuffer);
    if (data_02253B84 != 0) {
        data_02253B84(0x8000000, "recv buffer size = %d\n", data_02253B88->receiveSize);
    }
    if (data_02253B84 != 0) {
        data_02253B84(0x8000000, "send buffer size = %d\n", data_02253B88->sendSize);
    }
    data_02253B88->mode = mode;
    func_ov03_02248DD8(OV03_WH_BUSY);
    data_02253B88->param.tgid = tgid;
    data_02253B88->param.channel = channel;
    data_02253B88->param.beaconPeriod = sub_02010f74();
    data_02253B88->param.parentMaxSize = 0xd0;
    data_02253B88->param.childMaxSize = 0x44;
    data_02253B88->param.maxEntry = 2;
    data_02253B88->param.csFlag = 0;
    data_02253B88->param.multiBootFlag = 0;
    data_02253B88->param.entryFlag = 1;
    data_02253B88->param.ksFlag = mode == OV03_WH_KS_PARENT;
    if (mode == OV03_WH_MP_PARENT || mode == OV03_WH_KS_PARENT || mode == OV03_WH_DS_PARENT) {
        return func_ov03_02248D68();
    }
    if (data_02253B84 != 0) {
        data_02253B84(0x8000000, "unknown connect mode %d\n", mode);
    }
    return 0;
}

/* 0x02247D50 DWCi_MOV_WH_SetJudgeAcceptFunc */
void func_ov03_02247D50(Ov03JudgeAcceptFunc func)
{
    data_02253B88->judgeAccept = func;
}

/* 0x02247D24 DWCi_MOV_WH_GetSharedDataAdr */
u16 *func_ov03_02247D24(u16 aid)
{
    return sub_020124cc(data_02253B88->dataSharing, data_02253B88->dataSet, aid);
}

/* 0x02247C74 DWCi_MOV_WH_StepDS */
BOOL func_ov03_02247C74(const void *data)
{
    s32 result = sub_02012b70(data_02253B88->dataSharing, data, data_02253B88->dataSet);

    if (result == 7) { /* WM_ERRCODE_NO_CHILD */
        if (data_02253B84 != 0) {
            data_02253B84(0x8000000, "DWCi_MOV_WH_StepDataSharing - Warning No Child\n");
        }
        return 0;
    }
    if (result == 5) { /* WM_ERRCODE_NO_DATASET */
        if (data_02253B84 != 0) {
            data_02253B84(0x8000000, "DWCi_MOV_WH_StepDataSharing - Warning No DataSet\n");
        }
        func_ov03_02248DB8(result);
        return 0;
    }
    if (result != 0) {
        func_ov03_02248DB8(result);
        return 0;
    }
    return 1;
}

/* 0x02247C4C DWCi_MOV_WH_Reset */
void func_ov03_02247C4C(void)
{
    if (func_ov03_022484F8() == 0) {
        func_ov03_02248DD8(OV03_WH_FATAL);
    }
}

/* 0x02247AFC DWCi_MOV_WH_Finalize (public code, no C of ours) */
void func_ov03_02247AFC(void)
{
    if (data_02253B88->state == OV03_WH_IDLE) {
        if (data_02253B84 != 0) {
            data_02253B84(0x8000000, "already DWCi_MOV_WH_SYSSTATE_IDLE\n");
        }
        return;
    }
    if (data_02253B84 != 0) {
        data_02253B84(0x8000000, "DWCi_MOV_WH_Finalize, state = %d\n", data_02253B88->state);
    }
    if (data_02253B88->state != OV03_WH_KEYSHARING && data_02253B88->state != OV03_WH_DATASHARING &&
        data_02253B88->state != OV03_WH_CONNECTED) {
        func_ov03_02248DD8(OV03_WH_BUSY);
        func_ov03_02247C4C();
        return;
    }
    func_ov03_02248DD8(OV03_WH_BUSY);
    switch (data_02253B88->mode) {
    case OV03_WH_KS_CHILD:
        if (func_ov03_02248628() == 0) {
            func_ov03_02247C4C();
        }
        return;
    case OV03_WH_MP_CHILD:
    case OV03_WH_DS_CHILD:
        if (func_ov03_022485EC() == 0) {
            func_ov03_02247C4C();
        }
        return;
    case OV03_WH_KS_PARENT:
        if (func_ov03_0224878C() == 0) {
            func_ov03_02247C4C();
        }
        return;
    case OV03_WH_MP_PARENT:
    case OV03_WH_DS_PARENT:
        if (func_ov03_02248750() == 0) {
            func_ov03_02247C4C();
        }
        return;
    }
}

/* 0x02247AA0 DWCi_MOV_WH_End */
BOOL func_ov03_02247AA0(void)
{
    if (data_02253B88->state != OV03_WH_IDLE) {
        sub_02006fdc();
    }
    func_ov03_02248DD8(OV03_WH_BUSY);
    if (sub_02011bb0(func_ov03_02248490) != 2) {
        func_ov03_02248DD8(OV03_WH_ERROR);
        return 0;
    }
    return 1;
}
