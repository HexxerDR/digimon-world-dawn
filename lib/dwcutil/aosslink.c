/* ov03_0222a40c: access points for the AOSS client (aosslink.c of Nintendo's DWC utility): scan, connection with a WEP key and
 * disconnection over apc.c; a message queue turns the events of the wireless connection manager into waits.
 * Our own C. File border, names in the comments and struct fields from pokebw2, lib/dwcutil/src/aosslink.c (a newer version).
 * THUMB code. Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_lib_h.h"
#include "ov03_util.h"

/* the messages of the alarms, next to the events of apc.c */
#define ALARM_CONNECT 18
#define ALARM_SCAN 19

#define ALARM_TICKS 0x3fec42 /* 8 seconds */
#define SEARCH_OPTION 0x30bffe
#define WORK_SIZE 0x5890
#define SCAN_BUFFER_SIZE 0x3000
#define SCAN_MAX 0x40

/* what apc.c takes as the WEP key */
typedef struct {
    u8 mode; /* 1, 2, 3 = 40, 104, 128 bits */
    u8 index;
    u8 keys[4][20];
    u8 unk52[0x60 - 0x52];
} WepDesc;

typedef struct {
    u16 mask;
    u8 rate; /* in units of 500 kbit/s */
} RateEntry;

/* In the order of the public version, which gives the ROM's layout (the compiler sorts by size and mixes equal sizes) */
WepDesc data_0225232C; /* sWep */
/* The alignment is in the public version too; the ROM shows it: 0x14 bytes of filler in front, the start is a multiple of 32 */
Ov03BssDesc data_022523A0 __attribute__((aligned(32))); /* sBss */
Ov03MessageQueue data_0225230C; /* sAossApQueue */
s32 data_022522FC[4]; /* sAossApMessages */
void (*data_022522F8)(void *p); /* gAossApFree */
void *(*data_022522EC)(u32 size); /* gAossApAlloc */
void (*data_022522F0)(s32 mode); /* gAossApOnModeChange: told when the mode changes, never set */
void *data_022522F4; /* gAossApBlock: the work of apc.c */

RateEntry data_0225031C[12] = {
    { 0x0001, 2 },  { 0x0002, 4 },  { 0x0004, 11 }, { 0x0008, 12 }, { 0x0010, 18 }, { 0x0020, 22 },
    { 0x0040, 24 }, { 0x0080, 36 }, { 0x0100, 48 }, { 0x0200, 72 }, { 0x0400, 96 }, { 0x0800, 108 }
};

/* 0x0222A9F8 Set_WLLA_BSS_INFO: returns the capability */
s32 func_ov03_0222A9F8(const Ov03BssDesc *bss, Ov03AossAp *ap)
{
    s32 i;
    s32 count;
    s32 capability;
    RateEntry *entry;

    ap->ssidLength = bss->ssidLength;
    sub_0200745c(bss->ssid, ap->ssid, 0x20);
    ap->channel = bss->channel;
    sub_0200745c(bss->bssid, ap->bssid, 6);
    count = 0;
    for (i = 0, entry = data_0225031C; i < 12; i++) {
        if (bss->rateSetSupport & entry->mask) {
            ap->rates[count] = entry->rate;
            if (bss->rateSetBasic & entry->mask) {
                ap->rates[count] |= 0x80;
            }
            count++;
        }
        entry++;
    }
    ap->rateCount = count;
    ap->beaconPeriod = bss->beaconPeriod;
    capability = bss->capaInfo & 3;
    if (capability == 1) {
        ap->capability = 1;
        return 1;
    }
    if (capability == 2) {
        ap->capability = 2;
        return 2;
    }
    ap->capability = 0;
    return 0;
}

/* 0x0222A9C4 Get_WLLA_SSID_PARAM: puts the network's name in the description */
void func_ov03_0222A9C4(const Ov03AossTarget *target, Ov03BssDesc *bss)
{
    /* volatile as in our matched C (src/ov03): the ROM stores the 0 on the stack and reads it back. The public version has the SDK's
       inline MI_CpuClear16 here, which passes the 0 directly */
    volatile u16 zero;

    zero = 0;
    sub_02007444(zero, bss->ssid, 0x20);
    bss->ssidLength = target->ssidLength;
    sub_020075bc(target->ssid, bss->ssid, bss->ssidLength);
}

/* 0x0222A9B4 Set_WLLA_LINK_STAT */
s32 func_ov03_0222A9B4(Ov03AossLink *link, const Ov03BssDesc *bss, s32 connected)
{
    link->connected = connected;
    return func_ov03_0222A9F8(bss, &link->ap);
}

/* 0x0222A9A0 aoss_apc_callback */
void func_ov03_0222A9A0(s32 event, s32 param)
{
    sub_0200594c(&data_0225230C, event, 0);
}

/* 0x0222A98C alarmCallback */
void func_ov03_0222A98C(s32 message)
{
    sub_0200594c(&data_0225230C, message, 0);
}

/* 0x0222A89C AOSSi_InitLocal: 0 = ready, -1 = failed */
s32 func_ov03_0222A89C(void *(*alloc)(u32 size), void (*free)(void *p))
{
    BOOL ok = TRUE;
    s32 irq;
    void *work;
    s32 message;

    sub_020059f4(&data_0225230C, data_022522FC, 4);
    if (alloc == NULL || free == NULL) {
        return -1;
    }
    irq = sub_02006b84();
    data_022522EC = alloc;
    data_022522F8 = free;
    sub_02006b98(irq);
    work = data_022522EC(WORK_SIZE);
    data_022522F4 = work;
    if (work == NULL) {
        return -1;
    }
    if (!func_ov03_0222AA98(func_ov03_0222A9A0, work, WORK_SIZE)) {
        ok = FALSE;
    }
    while (ok) {
        sub_020058a0(&data_0225230C, &message, 1);
        switch (message) {
        case OV03_WCM_SEARCH_AROUND:
        case OV03_WCM_FOUND_AP:
            break;
        case OV03_WCM_STARTED:
            return 0;
        case 0:
        case OV03_WCM_UNKNOWN:
        case OV03_WCM_FAILED:
        case OV03_WCM_TERMINATED:
        case 7:
        case OV03_WCM_SEARCHING:
        case OV03_WCM_SEARCH_FAILED:
        case OV03_WCM_SEARCH_ENDED:
        case OV03_WCM_END_SEARCH_FAILED:
        case OV03_WCM_CONNECTED:
        case OV03_WCM_CONNECT_FAILED:
        case OV03_WCM_DISCONNECTED:
        case OV03_WCM_DISCONNECT_FAILED:
        default:
            ok = FALSE;
            break;
        }
    }
    data_022522F8(data_022522F4);
    return -1;
}

/* 0x0222A7E0 AOSSi_EndLocal: 0 = done, -1 = failed */
s32 func_ov03_0222A7E0(void)
{
    BOOL running = TRUE;
    s32 result = -1;
    s32 message;
    s32 irq;

    if (data_022522F8 == NULL) {
        return result;
    }
    if (func_ov03_0222AC40() == 0) {
        return -1;
    }
    do {
        sub_020058a0(&data_0225230C, &message, 1);
        switch (message) {
        case OV03_WCM_CLEANED_UP:
            running = FALSE;
            result = 0;
            data_022522F8(data_022522F4);
            break;
        case OV03_WCM_SEARCH_AROUND:
        case OV03_WCM_FOUND_AP:
            break;
        case 0:
        case OV03_WCM_UNKNOWN:
        case OV03_WCM_FAILED:
        case OV03_WCM_TERMINATED:
        case OV03_WCM_STARTED:
        case 7:
        case OV03_WCM_SEARCHING:
        case OV03_WCM_SEARCH_FAILED:
        case OV03_WCM_SEARCH_ENDED:
        case OV03_WCM_END_SEARCH_FAILED:
        case OV03_WCM_CONNECTED:
        case OV03_WCM_CONNECT_FAILED:
        case OV03_WCM_DISCONNECTED:
        case OV03_WCM_DISCONNECT_FAILED:
        case 16:
        case 17:
        case ALARM_CONNECT:
        case ALARM_SCAN:
        default:
            running = FALSE;
            break;
        }
    } while (running);
    irq = sub_02006b84();
    data_022522EC = NULL;
    data_022522F8 = NULL;
    sub_02006b98(irq);
    return result;
}

/* 0x0222A7A4 AOSSi_Disconnect: 0 = done, -1 = failed */
s32 func_ov03_0222A7A4(void)
{
    BOOL running = TRUE;
    s32 result = -1;
    s32 message;

    if (func_ov03_0222ACA8() != 0) {
        do {
            sub_020058a0(&data_0225230C, &message, 1);
            if (message == OV03_WCM_DISCONNECTED) {
                running = FALSE;
                result = 0;
            } else {
                running = FALSE;
            }
        } while (running);
    }
    return result;
}

/* 0x0222A614 AOSSi_WLANGetBSSList: lists the access points in memory of its own; 0 = done, -1 = failed */
s32 func_ov03_0222A614(Ov03AossApList **out)
{
    s32 result;
    BOOL running;
    Ov03BssDesc *buffer;
    s32 message;
    Ov03Alarm alarm;
    s32 count;
    BOOL ending;
    s32 rounds;
    Ov03BssDesc *bss;
    Ov03AossApList *list;
    s32 i;

    ending = FALSE;
    result = -1;
    running = TRUE;
    count = 0;
    rounds = 0;
    if (data_022522EC == NULL || data_022522F8 == NULL) {
        return -1;
    }
    bss = data_022522EC(SCAN_BUFFER_SIZE);
    if (bss == NULL) {
        return -1;
    }
    buffer = bss;
    if (func_ov03_0222AD2C(NULL, NULL, 0, SEARCH_OPTION) != 0) {
        sub_020069ec(&alarm);
        sub_02006834(&alarm, ALARM_TICKS, func_ov03_0222A98C, ALARM_SCAN);
        do {
            sub_020058a0(&data_0225230C, &message, 1);
            switch (message) {
            case ALARM_SCAN:
                if (!ending) {
                    if (rounds != 0) {
                        count = func_ov03_0222AE40((u8 *)bss, SCAN_MAX);
                    }
                    if (func_ov03_0222ACE8() == 0) {
                        goto cleanup;
                    }
                    ending = TRUE;
                }
                break;
            case OV03_WCM_FOUND_AP:
                if (!ending) {
                    if (rounds < 8) {
                        rounds++;
                    } else {
                        count = func_ov03_0222AE40((u8 *)bss, SCAN_MAX);
                        if (func_ov03_0222ACE8() == 0) {
                            goto cleanup;
                        }
                        ending = TRUE;
                    }
                }
                break;
            case OV03_WCM_SEARCH_ENDED:
                running = FALSE;
                result = 0;
                break;
            case OV03_WCM_SEARCH_AROUND:
            case OV03_WCM_SEARCHING:
            case ALARM_CONNECT:
                break;
            case 0:
            case OV03_WCM_UNKNOWN:
            case OV03_WCM_FAILED:
            case OV03_WCM_TERMINATED:
            case OV03_WCM_STARTED:
            case 7:
            case OV03_WCM_SEARCH_FAILED:
            case OV03_WCM_END_SEARCH_FAILED:
            case OV03_WCM_CONNECTED:
            case OV03_WCM_CONNECT_FAILED:
            case OV03_WCM_DISCONNECTED:
            case OV03_WCM_DISCONNECT_FAILED:
            case 16:
            case 17:
            default:
                goto cleanup;
            }
        } while (running);
        if (count != 0) {
            list = data_022522EC(sizeof(Ov03AossApList) + sizeof(Ov03AossAp) * (count - 1));
            if (list == NULL) {
                goto cleanup;
            }
        } else {
            list = data_022522EC(sizeof(Ov03AossApList));
            if (list == NULL) {
                goto cleanup;
            }
        }
        *out = list;
        list->count = count;
        for (i = 0; i < count; i++) {
            func_ov03_0222A9F8(bss, &list->aps[i]);
            bss++;
        }
    cleanup:
        sub_0200679c(&alarm);
        while (sub_020058a0(&data_0225230C, &message, 0) == 1) {
        }
    }
    data_022522F8(buffer);
    return result;
}

/* 0x0222A430 AOSSi_WLANConnect: 0 = connected, -1 = failed */
s32 func_ov03_0222A430(const Ov03AossTarget *target, Ov03AossLink *link)
{
    BOOL running = TRUE;
    s32 result;
    s32 tries;
    BOOL connecting = FALSE;
    u32 option;
    s32 message;
    Ov03Alarm alarm;

    result = -1;
    if (target->authAlgo == 0) {
        option = 0x80000;
    } else if (target->authAlgo == 1) {
        option = 0xc0000;
    }
    sub_02007528(&data_0225232C, 0, sizeof(data_0225232C));
    if (target->keyLength == 5) {
        data_0225232C.mode = 1;
    } else if (target->keyLength == 13) {
        data_0225232C.mode = 2;
    } else if (target->keyLength == 16) {
        data_0225232C.mode = 3;
    } else {
        return -1;
    }
    data_0225232C.index = 0;
    sub_020075bc(target->key, data_0225232C.keys[0], target->keyLength);
    sub_02084f54();
    if (func_ov03_0222AD2C(NULL, target->ssid, target->ssidLength, SEARCH_OPTION) != 0) {
        tries = 0;
        sub_020069ec(&alarm);
        sub_02006834(&alarm, ALARM_TICKS, func_ov03_0222A98C, ALARM_CONNECT);
        option |= 0x30000;
        do {
            sub_020058a0(&data_0225230C, &message, 1);
            switch (message) {
            case ALARM_CONNECT:
                if (!connecting) {
                    running = FALSE;
                }
                break;
            case OV03_WCM_FOUND_AP:
                if (!connecting) {
                    sub_0200679c(&alarm);
                    if (func_ov03_0222AE40((u8 *)&data_022523A0, 1) != 1) {
                        running = FALSE;
                    } else {
                        func_ov03_0222A9C4(target, &data_022523A0);
                        if (func_ov03_0222AB90(&data_022523A0, &data_0225232C, option) == 0) {
                            running = FALSE;
                        } else {
                            connecting = TRUE;
                        }
                    }
                }
                break;
            case OV03_WCM_SEARCH_ENDED:
                func_ov03_0222A9C4(target, &data_022523A0);
                if (func_ov03_0222AB90(&data_022523A0, &data_0225232C, option) == 0) {
                    running = FALSE;
                }
                break;
            case OV03_WCM_CONNECTED:
                result = 0;
                running = FALSE;
                break;
            case OV03_WCM_CONNECT_FAILED:
                if (++tries < 3) {
                    if (func_ov03_0222AB90(&data_022523A0, &data_0225232C, option) == 0) {
                        running = FALSE;
                    }
                } else {
                    running = FALSE;
                }
                break;
            case OV03_WCM_SEARCH_AROUND:
            case OV03_WCM_SEARCHING:
            case ALARM_SCAN:
                break;
            default:
                running = FALSE;
                break;
            }
        } while (running);
        sub_0200679c(&alarm);
        while (sub_020058a0(&data_0225230C, &message, 0) == 1) {
        }
    }
    func_ov03_0222A9B4(link, &data_022523A0, result == 0);
    return result;
}

/* 0x0222A428 AOSSi_Sleep */
void func_ov03_0222A428(u32 milliseconds)
{
    sub_02004b48(milliseconds);
}

/* 0x0222A40C AOSSi_Status */
s32 func_ov03_0222A40C(s32 mode)
{
    void (*onModeChange)(s32 mode) = data_022522F0;

    if (onModeChange != NULL) {
        onModeChange(mode);
    }
    return 0;
}
