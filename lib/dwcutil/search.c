/* ov03_02243bdc: the scan for access points of the Wi-Fi setup screen (search.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_lib_h.h"
#include "ov03_util.h"
#include "ov03_w5o15.h"

#define ENTRIES 20

/* wm.h of the SDK, only the fields that are known here */
typedef struct {
    u16 length;
    u16 rssi;
    u8 bssid[6]; /* 0x04 */
    u16 ssidLength; /* 0x0a */
    u8 ssid[0x20]; /* 0x0c */
    u16 capaInfo; /* 0x2c */
    u16 rateSetBasic;
    u16 rateSetSupport;
    u16 beaconPeriod;
    u16 dtimPeriod;
    u16 channel; /* 0x36 */
    u16 unk38[2];
    u16 gameInfoLength; /* 0x3c */
    u16 unk3E[(0xc0 - 0x3e) / 2];
} Ov03FoundAp; /* WMBssDesc; Ov03BssDesc of ov03_util.h has no field at 0x3c */

typedef struct {
    Ov03FoundAp *scanBuf;
    u16 scanBufSize;
    u16 channelList;
    u16 maxChannelTime; /* 0x08 */
    u8 bssid[6];
    u16 scanType; /* 0x10 */
    u16 ssidLength;
    u8 ssid[0x20]; /* 0x14 */
    u16 ssidMatchLength; /* 0x34 */
    u16 unk36[7];
} Ov03ScanExParam; /* WMScanExParam */

typedef struct {
    u16 apiid;
    u16 errcode;
    u16 unk04[2];
    u16 state; /* 0x08 */
    u16 unk0A[2];
    u16 bssDescCount; /* 0x0e */
    Ov03FoundAp *bssDesc[16]; /* 0x10 */
    u16 linkLevel[16]; /* 0x50 */
} Ov03StartScanExCallback; /* WMStartScanExCallback */

typedef struct {
    u16 state; /* 2 = idle */
    u8 unk02[0x7be];
} Ov03WmStatus; /* WMStatus */

typedef struct {
    u8 id;
    u8 length;
    u8 *data;
} Ov03OtherElement;

typedef struct {
    u8 count;
    Ov03OtherElement element[16];
} Ov03OtherElements; /* WMOtherElements */

typedef struct {
    u8 wmBuffer[0xf00];
    u8 scanBuffer[0x400]; /* 0x0f00 */
    Ov03ApEntry entries[ENTRIES]; /* 0x1300 */
    Ov03ScanExParam param; /* 0x1648 */
    Ov03WmStatus status; /* 0x168c */
    u8 stopping; /* 0x1e4c */
    u8 unk1E4D[0x13]; /* 0x1e60 bytes are allocated */
} Ov03Search;

const u8 data_022500B4[4] = { 0x00, 0x50, 0xf2, 0x01 }; /* begins the element of an access point with WPA */
const u8 data_022500B8[6] = { 0, 0, 0, 0, 0, 0 }; /* the BSSID of an entry not in use */
const Ov03ScanExParam data_022500C0 = { 0, 0x400, 0x3fff, 0, { 0xff, 0xff, 0xff, 0xff, 0xff, 0xff } }; /* all channels, any BSSID */

Ov03Search *data_02253B4C;

Ov03OtherElements sub_02010d64(Ov03FoundAp *desc); /* WM_GetOtherElements */
s32 sub_02011350(void *status); /* WM_ReadStatus */
s32 sub_02011710(void *callback, const void *param); /* WM_StartScanEx */

void func_ov03_02243BDC(const Ov03StartScanExCallback *cb);
void func_ov03_02243DFC(Ov03StartScanExCallback *cb);
BOOL func_ov03_02243F90(void);

/* 0x022440F0 DWCi_SEARCHlInit */
void func_ov03_022440F0(void)
{
    if (data_02253B4C != 0) {
        return;
    }
    data_02253B4C = func_ov03_0224BB24(sizeof(Ov03Search), 32);
}

/* 0x022440B4 DWCi_SEARCHlEnd */
void func_ov03_022440B4(void)
{
    if (data_02253B4C == 0) {
        return;
    }
    while (sub_020110c0() != 0x8000) {
    }
    func_ov03_0224BAD4(&data_02253B4C);
}

/* 0x02243FD0 DWCi_SEARCHlBegin */
BOOL func_ov03_02243FD0(void)
{
    sub_02007444(0, data_02253B4C->entries, sizeof(data_02253B4C->entries));
    if (sub_02011c38(data_02253B4C, func_ov03_02243DFC, 3) != 2) {
        return FALSE;
    }
    do {
        sub_02011350(&data_02253B4C->status);
    } while (data_02253B4C->status.state != 2);
    data_02253B4C->param = data_022500C0;
    data_02253B4C->param.scanBuf = (Ov03FoundAp *)data_02253B4C->scanBuffer;
    data_02253B4C->param.maxChannelTime = sub_02010ed0();
    if (func_ov03_02243F90()) {
        return TRUE;
    }
    return FALSE;
}

/* 0x02243F90 startScan */
BOOL func_ov03_02243F90(void)
{
    return sub_02011710(func_ov03_02243DFC, &data_02253B4C->param) == 2;
}

/* 0x02243EE0 DWCi_SEARCHlStop */
BOOL func_ov03_02243EE0(void)
{
    data_02253B4C->stopping = TRUE;
    sub_02011350(&data_02253B4C->status);
    if (data_02253B4C->status.state != 2) {
        if (sub_02011bf8(func_ov03_02243DFC) != 2) {
            return FALSE;
        }
        do {
            sub_02011350(&data_02253B4C->status);
        } while (data_02253B4C->status.state != 2);
    }
    if (sub_02011bb0(func_ov03_02243DFC) != 2) {
        return FALSE;
    }
    return TRUE;
}

/* 0x02243E80 DWCi_SEARCHlGetApInfo */
s32 func_ov03_02243E80(Ov03ApEntry **entries)
{
    s32 count = 0;
    s32 i;
    Ov03ApEntry *entry;

    *entries = data_02253B4C->entries;
    entry = *entries;
    for (i = 0; i < ENTRIES; i++) {
        if (sub_0201a1c0(entry->bssid, data_022500B8, 6) != 0) {
            count++;
        }
        entry++;
    }
    return count;
}

/* 0x02243DFC callback: scans again after each channel */
void func_ov03_02243DFC(Ov03StartScanExCallback *cb)
{
    if (cb->errcode != 0) {
        return;
    }
    if (data_02253B4C->stopping) {
        return;
    }
    if (cb->apiid != 0x26) {
        return;
    }
    switch (cb->state) {
    case 5: /* found some */
        func_ov03_02243BDC(cb);
        func_ov03_02243F90();
        break;
    case 4: /* found none */
        func_ov03_02243F90();
        break;
    default:
        sub_02006fdc();
        break;
    }
}

/* 0x02243BDC renewInfo: keeps the access points that have an SSID and are not a game's */
void func_ov03_02243BDC(const Ov03StartScanExCallback *cb)
{
    Ov03ApEntry *list = data_02253B4C->entries;
    Ov03OtherElements elements;
    Ov03FoundAp *desc;
    Ov03ApEntry *entry;
    s32 i;
    s32 j;
    s32 k;
    s32 count;

    sub_02005cac(data_02253B4C->scanBuffer, sizeof(data_02253B4C->scanBuffer));
    for (i = 0; i < cb->bssDescCount; i++) {
        desc = cb->bssDesc[i];
        if (desc->ssid[0] == '\0' || desc->gameInfoLength != 0) {
            continue;
        }
        for (j = 0; j < ENTRIES; j++) {
            if (sub_0201a1c0(desc->bssid, list[j].bssid, 6) == 0) {
                break;
            }
        }
        if (j == ENTRIES) {
            for (j = 0; j < ENTRIES; j++) {
                if (sub_0201a1c0(list[j].bssid, data_022500B8, 6) == 0) {
                    break;
                }
            }
            if (j == ENTRIES) {
                return;
            }
        }
        entry = &list[j];
        sub_020075bc(desc->bssid, entry->bssid, 6);
        sub_020075bc(desc->ssid, entry->ssid, 0x20);
        entry->linkLevel = cb->linkLevel[i];
        if (!(desc->capaInfo & 0x10)) {
            entry->security = OV03_AP_OPEN;
        } else {
            entry->security = OV03_AP_WEP;
            elements = sub_02010d64(desc);
            count = elements.count;
            for (k = 0; k < count; k++) {
                if (elements.element[k].id == 0x30) {
                    entry->security = OV03_AP_WPA;
                    break;
                }
                if (elements.element[k].id == 0xdd && elements.element[k].length >= 4 &&
                    sub_0201a1c0(elements.element[k].data, data_022500B4, 4) == 0) {
                    entry->security = OV03_AP_WPA;
                    break;
                }
            }
        }
    }
}
