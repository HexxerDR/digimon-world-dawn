/* dwc_ac_search of the DWC library (NitroDWC): the search for an access point: listens on every other channel, asks for the access
 * points that it found on their own channel, then for each SSID on the channels where a beacon came without one; twice.
 * Public code: hgss, lib/NitroDWC/src/ap_connect.c, except 02095710, 02095C5C, 02095D58, 02095DC4, 02095DF8 (our own C). Changed by
 * hand: types and names after pokebw2, lib/dwc/src/ac/dwc_ac_search.c, which also gives the file its name. */
#include <ac/dwc_ac_internal.h>

/* the bit that says that the channel is given, and the bit of the channel */
static const u32 DWC_AC_SEARCH_CHANNEL[13] = {
    0x8002, 0x8004, 0x8008, 0x8010, 0x8020, 0x8040, 0x8080, 0x8100, 0x8200, 0x8400, 0x8800, 0x9000, 0xa000,
};

static s8 GetStealthChannel(int no);
static u8 SearchStart(ACWORK * work);
static u8 SearchAround(ACWORK * work);
static u8 SearchAround2ndLap(ACWORK * work);
static u8 SearchDifferChannel(ACWORK * work);
static u8 SearchStealth(ACWORK * work);
static u8 NextSearchCheck(ACWORK * work, u8 state);
static u8 SearchEndCheck(ACWORK * work, u8 state);
static u8 CheckStartStealthSearch(ACWORK * work);
static s32 SearchChannel(const void * bssid, const void * ssid, int channel, u32 option);

u8 DWCi_AC_SearchAP (void)
{
    ACWORK * work = DWCi_AC_GetMemPtr(DWC_AC_WORK_SEARCH);
    u8 state = DWCi_AC_GetPhase();
    s32 phase = WCM_GetPhase();

    if (state == 2 && phase == WCM_PHASE_IDLE) {
        state = SearchStart(work);
    } else if (state == 6) {
        state = SearchEndCheck(work, state);
    } else if (phase == WCM_PHASE_IDLE || phase == WCM_PHASE_SEARCH) {
        state = SearchEndCheck(work, state);
        if (state != 7) {
            if (state == 3) {
                state = SearchAround(work);
            } else if (state == 4) {
                state = SearchDifferChannel(work);
            } else if (state == 5) {
                state = SearchStealth(work);
            }
        }
    }
    return state;
}

void DWCi_AC_SetStealthChannel (u32 channel)
{
    ACWORK * work = DWCi_AC_GetMemPtr(DWC_AC_WORK_SEARCH);

    if (channel > 13) {
        channel = 13;
    }
    work->stealthChannel |= 1 << (channel - 1);
}

static s8 GetStealthChannel (int no)
{
    ACWORK * work = DWCi_AC_GetMemPtr(DWC_AC_WORK_SEARCH);
    u16 channels = work->stealthChannel;
    u8 i;
    u8 count;

    if (channels == 0) {
        return -1;
    }
    for (i = 0, count = 0; i < 13; i++) {
        if (channels & (1 << i)) {
            if (count == no) {
                return i;
            }
            count++;
        }
    }
    return -1;
}

void DWCi_AC_SearchReStart (u8 state)
{
    ACWORK * work = DWCi_AC_GetMemPtr(DWC_AC_WORK_SEARCH);

    switch (state) {
    case 3:
        work->timeOut = OS_GetTick();
        SearchChannel(WCM_Bssid_Any, WCM_Essid_Any, work->tag, 0x200000);
        break;
    case 4:
        work->timeOut = OS_GetTick();
        SearchChannel(work->bssDesc[work->searchListNo].bssid, work->bssDesc[work->searchListNo].ssid, work->bssDesc[work->searchListNo].channel - 1, 0x300000);
        break;
    case 5:
        work->timeOut = OS_GetTick();
        SearchChannel(WCM_Bssid_Any, work->searchList[work->searchListNo].ssid, work->tag, 0x300000);
        break;
    }
}

static u8 SearchStart (ACWORK * work)
{
    work->timeOut = OS_GetTick();
    work->tag = 0;
    work->timeOut = OS_GetTick();
    SearchChannel(WCM_Bssid_Any, WCM_Essid_Any, work->tag, 0x200000);
    return 3;
}

static u8 SearchAround (ACWORK * work)
{
    if (OS_TicksToMilliSeconds(OS_GetTick() - work->timeOut) >= 300) {
        work->tag += 2;
        if (work->tag >= 13) {
            return NextSearchCheck(work, 3);
        }
        work->timeOut = OS_GetTick();
        SearchChannel(WCM_Bssid_Any, WCM_Essid_Any, work->tag, 0x200000);
    }
    return 3;
}

static u8 SearchAround2ndLap (ACWORK * work)
{
    work->attempts = 0;
    work->round++;
    DWCi_AC_MakeSearchList(0);
    work->tag = 1;
    return 3;
}

static u8 SearchDifferChannel (ACWORK * work)
{
    if (OS_TicksToMilliSeconds(OS_GetTick() - work->timeOut) >= 150 || work->findList[work->searchListNo].find == 1) {
        work->findList[work->searchListNo].find = 1;
        for (; work->searchListNo < work->candidateCount; work->searchListNo++) {
            if (!work->findList[work->searchListNo].find) {
                break;
            }
        }
        if (work->candidateCount <= work->searchListNo) {
            work->searchListNo = 0;
            return NextSearchCheck(work, 4);
        }
        work->timeOut = OS_GetTick();
        SearchChannel(work->bssDesc[work->searchListNo].bssid, work->bssDesc[work->searchListNo].ssid, work->bssDesc[work->searchListNo].channel - 1, 0x300000);
    }
    return 4;
}

static u8 SearchStealth (ACWORK * work)
{
    if (OS_TicksToMilliSeconds(OS_GetTick() - work->timeOut) >= 150 || work->searchList[work->searchListNo].find == 1) {
        work->searchList[work->searchListNo].find = 0;
        work->searchListNo++;
        if (work->searchListNum <= work->searchListNo) {
            work->attempts++;
            work->searchListNo = 0;
            work->tag = GetStealthChannel(work->attempts);
        }
        if (work->tag < 0) {
            work->attempts = 0;
            return NextSearchCheck(work, 5);
        }
        work->timeOut = OS_GetTick();
        SearchChannel(WCM_Bssid_Any, work->searchList[work->searchListNo].ssid, work->tag, 0x300000);
    }
    return 5;
}

static u8 NextSearchCheck (ACWORK * work, u8 state)
{
    switch (state) {
    case 3:
        if (work->candidateCount != 0 || work->stealthChannel != 0) {
            if (DWCi_AC_MakeSearchList(1)) {
                state = 4;
            } else {
                state = CheckStartStealthSearch(work);
            }
        } else if (work->round >= 1) {
            state = 6;
        } else {
            state = SearchAround2ndLap(work);
        }
        break;
    case 4:
        state = CheckStartStealthSearch(work);
        break;
    case 5:
        if (work->round >= 1) {
            state = 6;
        } else {
            state = SearchAround2ndLap(work);
        }
        break;
    }
    DWCi_AC_SearchReStart(state);
    return state;
}

static u8 SearchEndCheck (ACWORK * work, u8 state)
{
    u8 i;
    u8 count;

    if (state == 17) {
        return state;
    }
    count = work->candidateCount;
    for (i = 0; i < count; i++) {
        if (work->findList[i].state == 0) {
            break;
        }
    }
    if (state == 6) {
        if (count == i) {
            if (i == 0) {
                DWCi_AC_SetError(5);
            } else {
                DWCi_AC_SetError(6);
            }
            return 17;
        }
    } else {
        if (count == 0) {
            return state;
        }
        if (count == i) {
            return state;
        }
        if (work->findList[i].rssi < 20) {
            return state;
        }
    }
    work->connectNo = i;
    if (WCM_EndSearchAsync() != 1) {
        work->resumeState = state;
        state = 7;
    }
    return state;
}

static u8 CheckStartStealthSearch (ACWORK * work)
{
    if (work->stealthChannel != 0 && DWCi_AC_MakeSearchList(2)) {
        work->tag = GetStealthChannel(0);
        return 5;
    }
    if (work->round >= 1) {
        return 6;
    }
    return SearchAround2ndLap(work);
}

static s32 SearchChannel (const void * bssid, const void * ssid, int channel, u32 option)
{
    if (channel > 12) {
        channel = 12;
    }
    return WCM_SearchAsync((void *)bssid, (void *)ssid, option | DWC_AC_SEARCH_CHANNEL[channel]);
}
