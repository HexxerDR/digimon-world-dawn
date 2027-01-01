/* lib/dwcutil/search.c (ov03, 0x02243BDC): the scan for access points of the Wi-Fi setup screen (search.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/nitro_sdk.h"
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
    u16 cfpPeriodAndDuration[2];
    u16 gameInfoLength; /* 0x3c */
    u16 otherCountAndGameInfo[(0xc0 - 0x3e) / 2];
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
    u16 rsv2[7];
} Ov03ScanExParam; /* WMScanExParam */

typedef struct {
    u16 apiid;
    u16 errcode;
    u16 wlCmdIdAndResult[2];
    u16 state; /* 0x08 */
    u16 channelListAndReserved[2];
    u16 bssDescCount; /* 0x0e */
    Ov03FoundAp *bssDesc[16]; /* 0x10 */
    u16 linkLevel[16]; /* 0x50 */
} Ov03StartScanExCallback; /* WMStartScanExCallback */

typedef struct {
    u16 state; /* 2 = idle */
    u8 pad2[0x7be];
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
    u8 pad1E4D[0x13]; /* 0x1e60 bytes are allocated */
} Ov03Search;

/* 0x022500B4 */
const u8 WPA_BODY[4] = { 0x00, 0x50, 0xf2, 0x01 }; /* begins the element of an access point with WPA */
/* 0x022500B8 */
const u8 ESSID_EMPTY[6] = { 0, 0, 0, 0, 0, 0 }; /* the BSSID of an entry not in use */
/* 0x022500C0 */
const Ov03ScanExParam SCAN_PRM = { 0, 0x400, 0x3fff, 0, { 0xff, 0xff, 0xff, 0xff, 0xff, 0xff } }; /* all channels, any BSSID */

/* 0x02253B4C */
Ov03Search *MemSearch;

Ov03OtherElements WM_GetOtherElements(Ov03FoundAp *desc); /* WM_GetOtherElements */
s32 WM_ReadStatus(void *status); /* WM_ReadStatus */
s32 WM_StartScanEx(void *callback, const void *param); /* WM_StartScanEx */

void renewInfo(const Ov03StartScanExCallback *cb);
void search_callback(Ov03StartScanExCallback *cb);
BOOL search_startScan(void);

/* 0x022440F0 DWCi_SEARCHlInit */
void DWCi_SEARCHlInit(void)
{
    if (MemSearch != 0) {
        return;
    }
    MemSearch = DWCi_HEAPlAllocEx(sizeof(Ov03Search), 32);
}

/* 0x022440B4 DWCi_SEARCHlEnd */
void DWCi_SEARCHlEnd(void)
{
    if (MemSearch == 0) {
        return;
    }
    while (WM_GetAllowedChannel() != 0x8000) {
    }
    DWCi_HEAPlFree_(&MemSearch);
}

/* 0x02243FD0 DWCi_SEARCHlBegin */
BOOL DWCi_SEARCHlBegin(void)
{
    MIi_CpuClear16(0, MemSearch->entries, sizeof(MemSearch->entries));
    if (WM_Initialize(MemSearch, search_callback, 3) != 2) {
        return FALSE;
    }
    do {
        WM_ReadStatus(&MemSearch->status);
    } while (MemSearch->status.state != 2);
    MemSearch->param = SCAN_PRM;
    MemSearch->param.scanBuf = (Ov03FoundAp *)MemSearch->scanBuffer;
    MemSearch->param.maxChannelTime = WM_GetDispersionScanPeriod();
    if (search_startScan()) {
        return TRUE;
    }
    return FALSE;
}

/* 0x02243F90 startScan */
BOOL search_startScan(void)
{
    return WM_StartScanEx(search_callback, &MemSearch->param) == 2;
}

/* 0x02243EE0 DWCi_SEARCHlStop */
BOOL DWCi_SEARCHlStop(void)
{
    MemSearch->stopping = TRUE;
    WM_ReadStatus(&MemSearch->status);
    if (MemSearch->status.state != 2) {
        if (WM_Reset(search_callback) != 2) {
            return FALSE;
        }
        do {
            WM_ReadStatus(&MemSearch->status);
        } while (MemSearch->status.state != 2);
    }
    if (WM_End(search_callback) != 2) {
        return FALSE;
    }
    return TRUE;
}

/* 0x02243E80 DWCi_SEARCHlGetApInfo */
s32 DWCi_SEARCHlGetApInfo(Ov03ApEntry **entries)
{
    s32 count = 0;
    s32 i;
    Ov03ApEntry *entry;

    *entries = MemSearch->entries;
    entry = *entries;
    for (i = 0; i < ENTRIES; i++) {
        if (memcmp(entry->bssid, ESSID_EMPTY, 6) != 0) {
            count++;
        }
        entry++;
    }
    return count;
}

/* 0x02243DFC callback: scans again after each channel */
void search_callback(Ov03StartScanExCallback *cb)
{
    if (cb->errcode != 0) {
        return;
    }
    if (MemSearch->stopping) {
        return;
    }
    if (cb->apiid != 0x26) {
        return;
    }
    switch (cb->state) {
    case 5: /* found some */
        renewInfo(cb);
        search_startScan();
        break;
    case 4: /* found none */
        search_startScan();
        break;
    default:
        OS_Terminate();
        break;
    }
}

/* 0x02243BDC renewInfo: keeps the access points that have an SSID and are not a game's */
void renewInfo(const Ov03StartScanExCallback *cb)
{
    Ov03ApEntry *list = MemSearch->entries;
    Ov03OtherElements elements;
    Ov03FoundAp *desc;
    Ov03ApEntry *entry;
    s32 i;
    s32 j;
    s32 k;
    s32 count;

    DC_InvalidateRange(MemSearch->scanBuffer, sizeof(MemSearch->scanBuffer));
    for (i = 0; i < cb->bssDescCount; i++) {
        desc = cb->bssDesc[i];
        if (desc->ssid[0] == '\0' || desc->gameInfoLength != 0) {
            continue;
        }
        for (j = 0; j < ENTRIES; j++) {
            if (memcmp(desc->bssid, list[j].bssid, 6) == 0) {
                break;
            }
        }
        if (j == ENTRIES) {
            for (j = 0; j < ENTRIES; j++) {
                if (memcmp(list[j].bssid, ESSID_EMPTY, 6) == 0) {
                    break;
                }
            }
            if (j == ENTRIES) {
                return;
            }
        }
        entry = &list[j];
        MI_CpuCopy8(desc->bssid, entry->bssid, 6);
        MI_CpuCopy8(desc->ssid, entry->ssid, 0x20);
        entry->linkLevel = cb->linkLevel[i];
        if (!(desc->capaInfo & 0x10)) {
            entry->security = OV03_AP_OPEN;
        } else {
            entry->security = OV03_AP_WEP;
            elements = WM_GetOtherElements(desc);
            count = elements.count;
            for (k = 0; k < count; k++) {
                if (elements.element[k].id == 0x30) {
                    entry->security = OV03_AP_WPA;
                    break;
                }
                if (elements.element[k].id == 0xdd && elements.element[k].length >= 4 &&
                    memcmp(elements.element[k].data, WPA_BODY, 4) == 0) {
                    entry->security = OV03_AP_WPA;
                    break;
                }
            }
        }
    }
}
