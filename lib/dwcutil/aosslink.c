/* aosslink.c (ov03, 0x0222A40C): access points for the AOSS client (aosslink.c of Nintendo's DWC utility): scan, connection with a WEP key and
 * disconnection over apc.c; a message queue turns the events of the wireless connection manager into waits.
 * Our own C. File border, names in the comments and struct fields from pokebw2, lib/dwcutil/src/aosslink.c (a newer version).
 * THUMB code. Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/nitro_sdk.h"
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
    u8 pad52[0x60 - 0x52];
} WepDesc;

typedef struct {
    u16 mask;
    u8 rate; /* in units of 500 kbit/s */
} RateEntry;

/* In the order of the public version, which gives the ROM's layout (the compiler sorts by size and mixes equal sizes) */
/* 0x0225232C */
WepDesc wep_buf; /* sWep */
/* The alignment is in the public version too; the ROM shows it: 0x14 bytes of filler in front, the start is a multiple of 32 */
Ov03BssDesc connect_bssdesc __attribute__((aligned(32))); /* sBss */
/* 0x0225230C */
Ov03MessageQueue aoss_mq; /* sAossApQueue */
/* 0x022522FC */
s32 aoss_msgArray[4]; /* sAossApMessages */
void (*AOSSi_Free)(void *p); /* gAossApFree */
void *(*aosslink_AOSSi_Alloc)(u32 size); /* gAossApAlloc */
void (*aoss_callback)(s32 mode); /* gAossApOnModeChange: told when the mode changes, never set */
/* 0x022522F4 */
void *aoss_workbuffer; /* gAossApBlock: the work of apc.c */

/* 0x0225031C */
RateEntry rateset_table[12] = {
    { 0x0001, 2 },  { 0x0002, 4 },  { 0x0004, 11 }, { 0x0008, 12 }, { 0x0010, 18 }, { 0x0020, 22 },
    { 0x0040, 24 }, { 0x0080, 36 }, { 0x0100, 48 }, { 0x0200, 72 }, { 0x0400, 96 }, { 0x0800, 108 }
};

/* 0x0222A9F8 Set_WLLA_BSS_INFO: returns the capability */
s32 Set_WLLA_BSS_INFO(const Ov03BssDesc *bss, Ov03AossAp *ap)
{
    s32 i;
    s32 count;
    s32 capability;
    RateEntry *entry;

    ap->ssidLength = bss->ssidLength;
    MIi_CpuCopy16(bss->ssid, ap->ssid, 0x20);
    ap->channel = bss->channel;
    MIi_CpuCopy16(bss->bssid, ap->bssid, 6);
    count = 0;
    for (i = 0, entry = rateset_table; i < 12; i++) {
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
void Get_WLLA_SSID_PARAM(const Ov03AossTarget *target, Ov03BssDesc *bss)
{
    /* volatile as in our matched C (src/ov03): the ROM stores the 0 on the stack and reads it back. The public version has the SDK's
       inline MI_CpuClear16 here, which passes the 0 directly */
    volatile u16 zero;

    zero = 0;
    MIi_CpuClear16(zero, bss->ssid, 0x20);
    bss->ssidLength = target->ssidLength;
    MI_CpuCopy8(target->ssid, bss->ssid, bss->ssidLength);
}

/* 0x0222A9B4 Set_WLLA_LINK_STAT */
s32 Set_WLLA_LINK_STAT(Ov03AossLink *link, const Ov03BssDesc *bss, s32 connected)
{
    link->connected = connected;
    return Set_WLLA_BSS_INFO(bss, &link->ap);
}

/* 0x0222A9A0 aoss_apc_callback */
void aoss_apc_callback(s32 event, s32 param)
{
    OS_SendMessage(&aoss_mq, event, 0);
}

/* 0x0222A98C alarmCallback */
void aosslink_alarmCallback(s32 message)
{
    OS_SendMessage(&aoss_mq, message, 0);
}

/* 0x0222A89C AOSSi_InitLocal: 0 = ready, -1 = failed */
s32 AOSSi_InitLocal(void *(*alloc)(u32 size), void (*free)(void *p))
{
    BOOL ok = TRUE;
    s32 irq;
    void *work;
    s32 message;

    OS_InitMessageQueue(&aoss_mq, aoss_msgArray, 4);
    if (alloc == NULL || free == NULL) {
        return -1;
    }
    irq = OS_DisableInterrupts();
    aosslink_AOSSi_Alloc = alloc;
    AOSSi_Free = free;
    OS_RestoreInterrupts(irq);
    work = aosslink_AOSSi_Alloc(WORK_SIZE);
    aoss_workbuffer = work;
    if (work == NULL) {
        return -1;
    }
    if (!APC_Init(aoss_apc_callback, work, WORK_SIZE)) {
        ok = FALSE;
    }
    while (ok) {
        OS_ReceiveMessage(&aoss_mq, &message, 1);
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
    AOSSi_Free(aoss_workbuffer);
    return -1;
}

/* 0x0222A7E0 AOSSi_EndLocal: 0 = done, -1 = failed */
s32 AOSSi_EndLocal(void)
{
    BOOL running = TRUE;
    s32 result = -1;
    s32 message;
    s32 irq;

    if (AOSSi_Free == NULL) {
        return result;
    }
    if (APC_End() == 0) {
        return -1;
    }
    do {
        OS_ReceiveMessage(&aoss_mq, &message, 1);
        switch (message) {
        case OV03_WCM_CLEANED_UP:
            running = FALSE;
            result = 0;
            AOSSi_Free(aoss_workbuffer);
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
    irq = OS_DisableInterrupts();
    aosslink_AOSSi_Alloc = NULL;
    AOSSi_Free = NULL;
    OS_RestoreInterrupts(irq);
    return result;
}

/* 0x0222A7A4 AOSSi_Disconnect: 0 = done, -1 = failed */
s32 AOSSi_Disconnect(void)
{
    BOOL running = TRUE;
    s32 result = -1;
    s32 message;

    if (APC_Disconnect() != 0) {
        do {
            OS_ReceiveMessage(&aoss_mq, &message, 1);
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
s32 AOSSi_WLANGetBSSList(Ov03AossApList **out)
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
    if (aosslink_AOSSi_Alloc == NULL || AOSSi_Free == NULL) {
        return -1;
    }
    bss = aosslink_AOSSi_Alloc(SCAN_BUFFER_SIZE);
    if (bss == NULL) {
        return -1;
    }
    buffer = bss;
    if (APC_SearchStart(NULL, NULL, 0, SEARCH_OPTION) != 0) {
        OS_CreateAlarm(&alarm);
        OS_SetAlarm(&alarm, ALARM_TICKS, aosslink_alarmCallback, ALARM_SCAN);
        do {
            OS_ReceiveMessage(&aoss_mq, &message, 1);
            switch (message) {
            case ALARM_SCAN:
                if (!ending) {
                    if (rounds != 0) {
                        count = APC_GetAPList((u8 *)bss, SCAN_MAX);
                    }
                    if (APC_SearchEnd() == 0) {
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
                        count = APC_GetAPList((u8 *)bss, SCAN_MAX);
                        if (APC_SearchEnd() == 0) {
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
            list = aosslink_AOSSi_Alloc(sizeof(Ov03AossApList) + sizeof(Ov03AossAp) * (count - 1));
            if (list == NULL) {
                goto cleanup;
            }
        } else {
            list = aosslink_AOSSi_Alloc(sizeof(Ov03AossApList));
            if (list == NULL) {
                goto cleanup;
            }
        }
        *out = list;
        list->count = count;
        for (i = 0; i < count; i++) {
            Set_WLLA_BSS_INFO(bss, &list->aps[i]);
            bss++;
        }
    cleanup:
        OS_CancelAlarm(&alarm);
        while (OS_ReceiveMessage(&aoss_mq, &message, 0) == 1) {
        }
    }
    AOSSi_Free(buffer);
    return result;
}

/* 0x0222A430 AOSSi_WLANConnect: 0 = connected, -1 = failed */
s32 AOSSi_WLANConnect(const Ov03AossTarget *target, Ov03AossLink *link)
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
    MI_CpuFill8(&wep_buf, 0, sizeof(wep_buf));
    if (target->keyLength == 5) {
        wep_buf.mode = 1;
    } else if (target->keyLength == 13) {
        wep_buf.mode = 2;
    } else if (target->keyLength == 16) {
        wep_buf.mode = 3;
    } else {
        return -1;
    }
    wep_buf.index = 0;
    MI_CpuCopy8(target->key, wep_buf.keys[0], target->keyLength);
    WCM_ClearApList();
    if (APC_SearchStart(NULL, target->ssid, target->ssidLength, SEARCH_OPTION) != 0) {
        tries = 0;
        OS_CreateAlarm(&alarm);
        OS_SetAlarm(&alarm, ALARM_TICKS, aosslink_alarmCallback, ALARM_CONNECT);
        option |= 0x30000;
        do {
            OS_ReceiveMessage(&aoss_mq, &message, 1);
            switch (message) {
            case ALARM_CONNECT:
                if (!connecting) {
                    running = FALSE;
                }
                break;
            case OV03_WCM_FOUND_AP:
                if (!connecting) {
                    OS_CancelAlarm(&alarm);
                    if (APC_GetAPList((u8 *)&connect_bssdesc, 1) != 1) {
                        running = FALSE;
                    } else {
                        Get_WLLA_SSID_PARAM(target, &connect_bssdesc);
                        if (APC_Connect(&connect_bssdesc, &wep_buf, option) == 0) {
                            running = FALSE;
                        } else {
                            connecting = TRUE;
                        }
                    }
                }
                break;
            case OV03_WCM_SEARCH_ENDED:
                Get_WLLA_SSID_PARAM(target, &connect_bssdesc);
                if (APC_Connect(&connect_bssdesc, &wep_buf, option) == 0) {
                    running = FALSE;
                }
                break;
            case OV03_WCM_CONNECTED:
                result = 0;
                running = FALSE;
                break;
            case OV03_WCM_CONNECT_FAILED:
                if (++tries < 3) {
                    if (APC_Connect(&connect_bssdesc, &wep_buf, option) == 0) {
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
        OS_CancelAlarm(&alarm);
        while (OS_ReceiveMessage(&aoss_mq, &message, 0) == 1) {
        }
    }
    Set_WLLA_LINK_STAT(link, &connect_bssdesc, result == 0);
    return result;
}

/* 0x0222A428 AOSSi_Sleep */
void AOSSi_Sleep(u32 milliseconds)
{
    OS_Sleep(milliseconds);
}

/* 0x0222A40C AOSSi_Status */
s32 AOSSi_Status(s32 mode)
{
    void (*onModeChange)(s32 mode) = aoss_callback;

    if (onModeChange != NULL) {
        onModeChange(mode);
    }
    return 0;
}
