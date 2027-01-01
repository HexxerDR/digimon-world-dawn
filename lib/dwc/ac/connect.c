/* dwc_ac_connect of the DWC library (NitroDWC): the connection to the access point that the search has chosen, states 7 and 8 of the
 * automatic connection: 7 settles the setting and its WEP key, 8 connects, with three attempts.
 * Public code: pokeheartgold, lib/NitroDWC/src/ap_connect_control.c; types, names and the borders of the file after pokebw2,
 * lib/dwc/src/ac/dwc_ac_connect.c (both newer versions). Changed by hand, after the ROM and our own matched C
 * (src/arm9/func_<address>.c):
 *  GetWepKey 02094860: copies the whole room of a key (0x50 bytes), and all four keys of the second kind with a zero behind them;
 *  ConnectAP 02094B38: our own form. */
#include <ac/dwc_ac_internal.h>
#include <string.h>
#include "ac/dwc_ac_wepkey.h"

static u8 ConnectStart(ACWORK * work);
static u8 ConnectAP(ACWORK * work);
static u8 GetConnectType(ACWORK * work);
static u32 GetPowerMode(const ACWORK * work);
static u32 GetAuthMode(const ACWORK * work);
static BOOL GetWepKey(const ACWORK * work, u32 id, WCMWepDesc * desc);

u8 DWCi_AC_ConnectAP (void)
{
    u8 state = DWCi_AC_GetPhase();
    ACWORK * work = DWCi_AC_GetMemPtr(DWC_AC_WORK_SEARCH);

    switch (state) {
    case 7:
        state = ConnectStart(work);
        break;
    case 8:
        state = ConnectAP(work);
        break;
    }
    return state;
}

/* the privacy bit of the access point has to agree with the key; 9 goes on with the next candidate */
static u8 ConnectStart (ACWORK * work)
{
    WMBssDesc * bss = &work->bssDesc[work->connectNo];

    work->connectApType = GetConnectType(work);
    MI_CpuClear8(&work->wepKey, sizeof(work->wepKey));
    if (GetWepKey(work, work->connectApType, &work->wepKey)) {
        work->sharedKey = 1;
        if (!((bss->capaInfo >> 4) & 1)) {
            work->findList[work->connectNo].state = 3;
            return 9;
        }
        if (work->connectApType == 6 && bss->ssid[9] == 0) {
            work->findList[work->connectNo].state = 3;
            return 9;
        }
    } else {
        work->sharedKey = 0;
        if (((bss->capaInfo >> 4) & 1) == 1) {
            work->findList[work->connectNo].state = 3;
            return 9;
        }
    }
    work->attempts = 0;
    work->failureReason = 0;
    return 8;
}

static u8 ConnectAP (ACWORK * work)
{
    s32 phase = WCM_GetPhase();
    WMBssDesc * bss = &work->bssDesc[work->connectNo];

    if (phase == WCM_PHASE_IDLE) {
        u32 option = GetPowerMode(work);

        work->attempts++;
        if (work->attempts > 3) {
            work->attempts = 0;
            work->findList[work->connectNo].state = 1;
            return 9;
        }
        if (work->attempts != 1) {
            if (work->failureReason == 1) {
                work->sharedKey = 0;
            } else if (work->failureReason == 2) {
                work->attempts = 0;
                work->findList[work->connectNo].state = 3;
                return 9;
            } else if (work->failureReason == 3) {
                work->attempts = 0;
                work->findList[work->connectNo].state = 4;
                return 9;
            } else if (work->attempts == 3) {
                work->sharedKey = 0;
            }
        }
        WCM_ConnectAsync(bss, &work->wepKey, option | GetAuthMode(work));
    } else if (phase == WCM_PHASE_DCF) {
        work->attempts = 0;
        work->timeOut = OS_GetTick();
        return 10;
    }
    return 8;
}

/* which setting the candidate belongs to. If more than one has its SSID, the first is taken and the others are marked;
 * the next call takes the next one that is marked */
static u8 GetConnectType (ACWORK * work)
{
    WMBssDesc * bss = &work->bssDesc[work->connectNo];
    int id = 0;
    int i;
    int matches;

    if (work->sameSsid == 0) {
        matches = id;
        if (bss->ssidLength == sizeof(bss->ssid)) {
            id = DWCi_AC_CheckNintendoSSID(bss);
            if (id > 0) {
                matches++;
            } else {
                id = 0;
            }
        } else if (bss->ssidLength == 8) {
            id = DWCi_AC_CheckFreespot(bss);
            if (id != 0) {
                matches++;
            } else {
                id = 0;
            }
        }
        for (i = 0; i < work->searchListNum; i++) {
            if (bss->ssidLength == work->searchList[i].length
                && strncmp((const char *)bss->ssid, (const char *)work->searchList[i].ssid, bss->ssidLength) == 0) {
                if (matches == 0) {
                    id = work->searchList[i].type;
                } else {
                    work->searchList[i].duplicate = 1;
                    work->sameSsid = 1;
                }
                matches++;
            }
        }
    } else {
        i = id;
        matches = id;
        for (; i < work->searchListNum; i++) {
            if (work->searchList[i].duplicate == 1) {
                if (matches == 0) {
                    work->searchList[i].duplicate = 0;
                    id = work->searchList[i].type;
                }
                matches++;
            }
        }
        if (matches == 1) {
            work->sameSsid = 0;
        }
    }
    return id;
}

static u32 GetPowerMode (const ACWORK * work)
{
    return work->radioOn == 1 ? WCM_OPTION_POWER_ACTIVE : WCM_OPTION_POWER_SAVE;
}

static u32 GetAuthMode (const ACWORK * work)
{
    return work->sharedKey == 1 ? WCM_OPTION_AUTH_SHAREDKEY : WCM_OPTION_AUTH_OPENSYSTEM;
}

/* 0 to 2 the WEP key of the three settings, 3 to 5 their second keys of 40 bits, 6 and 7 Nintendo's own access points, whose key is
 * made from the SSID, 8 and 9 have none.
 * BUG: the setting has 0x40 bytes of keys, 0x50 are copied (020948B8), so the key is followed by the IP addresses */
static BOOL GetWepKey (const ACWORK * work, u32 id, WCMWepDesc * desc)
{
    const DWCMemPage * setting = work->userInfo;

    switch (id) {
    case 2:
        setting++;
    case 1:
        setting++;
    case 0:
        desc->mode = setting->ap.wepMode;
        MI_CpuCopy8(setting->ap.wep, desc->key, sizeof(desc->key));
        break;
    case 5:
        setting++;
    case 4:
        setting++;
    case 3:
        desc->mode = WCM_WEPMODE_40;
        MI_CpuCopy8(setting->ap.wep2, desc->key, sizeof(setting->ap.wep2));
        desc->key[sizeof(setting->ap.wep2)] = 0;
        break;
    case 6:
        desc->mode = WCM_WEPMODE_104;
        DWCi_AC_GetNintendoUSBWepKey(work->bssDesc[work->connectNo].ssid, desc->key);
        break;
    case 7:
        desc->mode = WCM_WEPMODE_104;
        DWCi_AC_GetNintendoShopWepKey(work->bssDesc[work->connectNo].ssid, desc->key);
        break;
    case 8:
    case 9:
        break;
    }
    return desc->mode != WCM_WEPMODE_NONE ? TRUE : FALSE;
}
