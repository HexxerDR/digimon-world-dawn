/* dwc_ac_aplist of the DWC library (NitroDWC): the SSIDs that the search for an access point looks for, and the access points that it
 * still has to visit.
 * Public code: hgss, lib/NitroDWC/src/ap_connect.c and ap_connect_control.c, except 020954B4 and 02095504 (our own C). Changed by hand:
 * types and names after pokebw2, lib/dwc/src/ac/dwc_ac_aplist.c, which also gives the file its name and its borders. */
#include <string.h>
#include <ac/dwc_ac_internal.h>

/* Order after pokebw2, which has no Wayport any more; WAYPORT_SSID stands first in the ROM (0211BA50, before FREESPOT_SSID 0211BA58), as in
 * pokediamond (overlay 4, 0220BADC) and hgss. */
static const u8 WAYPORT_SSID[8] = { 'W', 'a', 'y', 'p', 'o', 'r', 't', '2' };
static const u8 FREESPOT_SSID[8] = { 'F', 'R', 'E', 'E', 'S', 'P', 'O', 'T' };
static const u8 NINTENDOWFC_SSID[] = "NINTENDOWFC";
static char NWCUSBAP_SSID[] = "NWCUSBAP";

static u8 MakeAroundList(ACWORK * work);
static u8 MakeStealthList(ACWORK * work);
static u8 MakeUserList(ACWORK * work);
static u8 MakeDifferChannelList(ACWORK * work);
static u8 CheckDifferChannelStart(ACWORK * work);

BOOL DWCi_AC_MakeSearchList (u32 step)
{
    ACWORK * work = DWCi_AC_GetMemPtr(DWC_AC_WORK_SEARCH);

    switch (step) {
    case 0:
        MI_CpuClear32(work->searchList, sizeof(work->searchList));
        work->searchListNum = MakeAroundList(work);
        break;
    case 1:
        work->searchListNum = MakeDifferChannelList(work);
        work->searchListNo = CheckDifferChannelStart(work);
        break;
    case 2:
        MI_CpuClear32(work->searchList, sizeof(work->searchList));
        work->searchListNo = 0;
        work->searchListNum = MakeStealthList(work);
        break;
    }
    return work->searchListNum;
}

int DWCi_AC_CheckFreespot (const WMBssDesc * bss)
{
    ACWORK * work = DWCi_AC_GetMemPtr(DWC_AC_WORK_SEARCH);

    if (work->mode == 0 || work->mode == 6) {
        if (strncmp((const char *)bss->ssid, (const char *)FREESPOT_SSID, sizeof(FREESPOT_SSID)) == 0) {
            return 8;
        }
    }
    return 0;
}

static u8 MakeAroundList (ACWORK * work)
{
    ACSL * target = work->searchList;
    u8 count = MakeUserList(work);

    target += count;
    if (work->mode == 0 || work->mode == 6) {
        MI_CpuCopy8(FREESPOT_SSID, target->ssid, sizeof(FREESPOT_SSID));
        target->length = sizeof(FREESPOT_SSID);
        target->type = 8;
        count++;
    }
    return count;
}

static u8 MakeStealthList (ACWORK * work)
{
    u8 count;
    ACSL * target = work->searchList;

    count = MakeUserList(work);
    target += count;
    if (work->mode == 0 || work->mode == 4) {
        MI_CpuCopy8(NWCUSBAP_SSID, target->ssid, 8);
        target->length = 8;
        target->type = 6;
        count++;
        target++;
    }
    if (work->mode == 0 || work->mode == 7) {
        MI_CpuCopy8(WAYPORT_SSID, target->ssid, sizeof(WAYPORT_SSID));
        target->length = sizeof(WAYPORT_SSID);
        target->type = 9;
        count++;
        target++;
    }
    if (work->mode == 0 || work->mode == 8) {
        MI_CpuCopy8(NINTENDOWFC_SSID, target->ssid, 11);
        target->length = 11;
        target->type = 10;
        count++;
    }
    return count;
}

static inline BOOL AddTarget (ACSL * target, const u8 * ssid, s32 id)
{
    u8 length;

    for (length = 0; length < 32; length++) {
        if (ssid[length] == 0) {
            break;
        }
        target->ssid[length] = ssid[length];
    }
    if (length != 0) {
        target->length = length;
        target->type = id;
        return TRUE;
    }
    return FALSE;
}

static u8 MakeUserList (ACWORK * work)
{
    int i;
    u8 count = 0;
    DWCMemPage * setting = work->userInfo;
    ACSL * target = work->searchList;

    for (i = 0; i < 3; i++, setting++) {
        if (work->mode != 0 && work->mode != i + 1) {
            continue;
        }
        if (setting->ap.setType == DWC_SETTYPE_NONE) {
            continue;
        }
        if (AddTarget(target, setting->ap.ssid[0], i)) {
            count++;
            target++;
        }
        if (setting->ap.setType == DWC_SETTYPE_AOSS) {
            if (AddTarget(target, setting->ap.ssid[1], i + 3)) {
                count++;
                target++;
            }
        }
    }
    return count;
}

static u8 MakeDifferChannelList (ACWORK * work)
{
    int i;
    u8 count = 0;

    for (i = 0; i < work->candidateCount; i++) {
        if (work->findList[i].state == 0 && work->bssDesc[i].channel - 1 != work->findList[i].channel) {
            work->findList[i].find = 0;
            count++;
        } else {
            work->findList[i].find = 1;
        }
    }
    return count;
}

static u8 CheckDifferChannelStart (ACWORK * work)
{
    u8 i;
    u8 first = 0;
    u8 count = work->candidateCount;

    for (i = 0; i < count; i++) {
        if (work->findList[i].find == 0) {
            first = i;
            break;
        }
    }
    return first;
}
