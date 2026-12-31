/* dwc_ac_wcm of the DWC library (NitroDWC): takes in what the wireless manager reports to the automatic connection: the access points
 * that the search finds go, sorted by their signal, into the list of candidates, the reason of a failed connection into the work.
 * Public code: pokeheartgold, lib/NitroDWC/src/ap_connect_control.c; types, names and the borders of the file after pokebw2,
 * lib/dwc/src/ac/dwc_ac_wcm.c (both newer versions). Changed by hand, after the ROM and our own matched C (src/arm9/func_<address>.c):
 *  SetDataListTail 02094328, UpDateList 020942A8, DWCi_AC_CheckNintendoSSID 02094598: our own form;
 *  CompareListDiff 02094470: as our own C with the candidate's length in a variable (registers r6 to r8 at 020944A8 to 020944CC);
 *  DWCi_AC_GetBeacon 0209464C: older version, with || where the newer ones have &&. */
#include <ac/dwc_ac_internal.h>
#include <string.h>
#include "ac/dwc_ac_wepkey.h"

/* the signal in decibels: the lowest two bits say how the receiver was set */
#define RSSI_LEVEL(rssi) (((rssi) & 2) ? (u8)((rssi) >> 2) : (u8)(((rssi) >> 2) + 0x19))

static void DWCi_AC_GetBeacon(const WMBssDesc * bss);
static int CompareList(const WMBssDesc * bss, int count, const ACSL * targets);
static int CompareListDiff(const WMBssDesc * bss, ACWORK * work);
static int AddList(int id, const WMBssDesc * bss, u8 tag, ACWORK * work);
static void SetDataListTail(u8 id, const WMBssDesc * bss, u8 tag, ACWORK * work);
static void UpDateList(int slot, const WMBssDesc * bss, u8 tag, ACWORK * work);
static void SortList(int slot, ACWORK * work);

void DWCi_AC_CallBackWCM (WCMNotice * notice)
{
    ACWORK * work = DWCi_AC_GetMemPtr(DWC_AC_WORK_SEARCH);

    if (notice->notify == WCM_NOTIFY_CONNECT) {
        if (notice->result == WCM_RESULT_SUCCESS) {
            return;
        }
        switch (notice->parameter[1].n) {
        case 13:
            work->failureReason = 1;
            break;
        case 15:
            work->failureReason = 2;
            break;
        case 17:
            work->failureReason = 3;
            break;
        default:
            work->failureReason = 4;
            break;
        }
    } else if (notice->notify == WCM_NOTIFY_FOUND_AP) {
        DWCi_AC_GetBeacon(notice->parameter[0].p);
    }
}

/* BUG: || where the newer versions have &&: every SSID of one character counts as hidden, and every SSID that starts with a space
 * (020946D0 to 020946E0) */
static void DWCi_AC_GetBeacon (const WMBssDesc * bss)
{
    int id = -1;
    u8 tag;
    ACWORK * work = DWCi_AC_GetMemPtr(DWC_AC_WORK_SEARCH);

    ((ACHOLD *)DWCi_AC_GetMemPtr(DWC_AC_WORK_MAIN))->findAP = 1;
    switch (DWCi_AC_GetPhase()) {
    case 3:
        tag = work->tag;
        if (bss->ssidLength == 0 || bss->ssid[0] == 0) {
            DWCi_AC_SetStealthChannel(bss->channel);
        } else if (bss->ssidLength == 1 || bss->ssid[0] == ' ') {
            DWCi_AC_SetStealthChannel(bss->channel);
            id = CompareList(bss, work->searchListNum, work->searchList);
        } else {
            id = CompareList(bss, work->searchListNum, work->searchList);
        }
        break;
    case 4:
        tag = work->bssDesc[work->searchListNo].channel - 1;
        id = CompareListDiff(bss, work);
        if (id >= 0) {
            work->findList[work->searchListNo].find = 1;
        }
        break;
    case 5:
        tag = work->tag;
        id = CompareList(bss, 1, &work->searchList[work->searchListNo]);
        if (id >= 0) {
            work->searchList[work->searchListNo].find = 1;
        }
        break;
    default:
        return;
    }
    if (id < 0) {
        return;
    }
    SortList(AddList(id, bss, tag, work), work);
}

/* 6 for Nintendo's USB adapter, 7 for a Nintendo Zone in a shop, by the SSID of 32 characters */
int DWCi_AC_CheckNintendoSSID (const WMBssDesc * bss)
{
    ACWORK * work = DWCi_AC_GetMemPtr(DWC_AC_WORK_SEARCH);

    if (work->mode == 0 || work->mode == 4) {
        if ((u8)((bss->capaInfo >> 4) & 1) == 1 && DWCi_AC_CheckNintendoUsbAP(bss->ssid) == TRUE) {
            return 6;
        }
    }
    if (work->mode == 0 || work->mode == 5) {
        if ((u8)((bss->capaInfo >> 4) & 1) == 1 && DWCi_AC_CheckNintendoShopAP(bss->ssid) == TRUE) {
            return 7;
        }
    }
    return -1;
}

static int CompareList (const WMBssDesc * bss, int count, const ACSL * targets)
{
    int i;
    u16 length;

    if (bss->ssidLength == sizeof(bss->ssid)) {
        int id = DWCi_AC_CheckNintendoSSID(bss);

        if (id > 0) {
            return id;
        }
    }
    i = 0;
    if (i < count) {
        length = bss->ssidLength;
        do {
            if ((u8)length == targets->length && strncmp((const char *)bss->ssid, (const char *)targets->ssid, length) == 0) {
                return targets->type;
            }
            i++;
            targets++;
        } while (i < count);
    }
    return -1;
}

static int CompareListDiff (const WMBssDesc * bss, ACWORK * work)
{
    int i;
    u8 count;
    u16 length;

    if (bss->ssidLength == sizeof(bss->ssid)) {
        int id = DWCi_AC_CheckNintendoSSID(bss);

        if (id > 0) {
            return id;
        }
    }
    count = work->candidateCount;
    i = 0;
    if (i < count) {
        length = bss->ssidLength;
        do {
            int candidateLength = work->bssDesc[i].ssidLength;

            if (length == candidateLength
                && strncmp((const char *)bss->ssid, (const char *)work->bssDesc[i].ssid, length) == 0) {
                return work->findList[i].type;
            }
            i++;
        } while (i < count);
    }
    return -1;
}

static int AddList (int id, const WMBssDesc * bss, u8 tag, ACWORK * work)
{
    u8 count;
    int i;
    int found;

    count = work->candidateCount;
    found = -1;
    for (i = 0; i < count; i++) {
        const u8 * bssid = work->bssDesc[i].bssid;

        if (bss->bssid[0] == bssid[0] && bss->bssid[1] == bssid[1] && bss->bssid[2] == bssid[2] && bss->bssid[3] == bssid[3]
            && bss->bssid[4] == bssid[4] && bss->bssid[5] == bssid[5]) {
            found = i;
            break;
        }
    }
    if (found == -1) {
        SetDataListTail(id, bss, tag, work);
        found = DWC_AC_CANDIDATE_MAX;
        if (work->candidateCount < DWC_AC_CANDIDATE_MAX) {
            work->candidateCount++;
        }
    } else {
        UpDateList(found, bss, tag, work);
    }
    return found;
}

/* a new candidate goes behind the end of the list; SortList moves it to its place */
static void SetDataListTail (u8 id, const WMBssDesc * bss, u8 tag, ACWORK * work)
{
    WMBssDesc * dest = &work->bssDesc[DWC_AC_CANDIDATE_MAX];
    ACFL * info = &work->findList[DWC_AC_CANDIDATE_MAX];

    info->type = id;
    info->rssi = RSSI_LEVEL(bss->rssi);
    info->channel = tag;
    MI_CpuCopy32(bss, dest, sizeof(WMBssDesc));
}

static void UpDateList (int slot, const WMBssDesc * bss, u8 tag, ACWORK * work)
{
    WMBssDesc * dest = &work->bssDesc[slot];
    ACFL * info = &work->findList[slot];
    int level = RSSI_LEVEL(bss->rssi);

    if ((u8)level > info->rssi) {
        info->rssi = level;
        info->channel = tag;
    }
    MI_CpuCopy32(bss, dest, sizeof(WMBssDesc));
}

/* moves the candidate forward as long as its signal is not weaker than that of the one before it, then clears the place behind the list */
static void SortList (int slot, ACWORK * work)
{
    ACFL tmpInfo;
    WMBssDesc tmpBss;
    int prev;
    ACFL * infos = work->findList;
    WMBssDesc * candidates = work->bssDesc;

    for (prev = slot - 1; prev >= 0; prev--) {
        if (infos[slot].rssi < infos[prev].rssi) {
            break;
        }
        MI_CpuCopy32(&infos[prev], &tmpInfo, sizeof(ACFL));
        MI_CpuCopy32(&infos[slot], &infos[prev], sizeof(ACFL));
        MI_CpuCopy32(&tmpInfo, &infos[slot], sizeof(ACFL));
        MI_CpuCopy32(&candidates[prev], &tmpBss, sizeof(WMBssDesc));
        MI_CpuCopy32(&candidates[slot], &candidates[prev], sizeof(WMBssDesc));
        MI_CpuCopy32(&tmpBss, &candidates[slot], sizeof(WMBssDesc));
        slot = prev;
    }
    MI_CpuClear32(&infos[DWC_AC_CANDIDATE_MAX], sizeof(ACFL));
    MI_CpuClear32(&candidates[DWC_AC_CANDIDATE_MAX], sizeof(WMBssDesc));
}
