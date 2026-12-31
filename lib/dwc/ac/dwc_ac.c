/* dwc_ac of the DWC library (NitroDWC): the automatic connection's core: its blocks of memory and the step of its state machine
 * (DWC_AC_Process), whose states the other ac files run: 1 starts the wireless manager, 2 to 6 the search, 7 and 8 the connection to the
 * access point, 9 its end, 10 to 15 the sockets, 16 the connection is up, 17 takes everything down, 18 has failed.
 * Public code: pokeheartgold, lib/NitroDWC/src/ap_connect_control.c; types, names and the borders of the file after pokebw2,
 * lib/dwc/src/ac/dwc_ac.c (both newer versions). Changed by hand, after the ROM and our own matched C (src/arm9/func_<address>.c):
 *  CheckDuplicate 020939E0, DWCi_AC_SetApType 02093AD4, DWCi_AC_GetPhase 02093B38, DWCi_AC_FreeAll 02093C18, DWCi_AC_Free 02093D28,
 *  DWC_AC_Create 02093FE8: older versions, without the spot information and without the tests of sHold for NULL.
 *  The five pointers are variables of their own (the ROM has an address word for each), not a struct; they are defined in the order in
 *  which DWC_AC_Create fills them, which gives the ROM's order (021F4FF4 to 021F5004). */
#include <ac/dwc_ac_internal.h>
#include <string.h>

static ACHOLD * sHold;
static ACWORK * sWork;
static void * sWcmWork;
static void * sSocConfig;
static DWCNetcheckParam * sMemFuncs;

static void * DWCi_AC_Alloc(u32 flag, s32 size);
static void DWCi_AC_Free(u32 flag, void * block, s32 size);
static void DWCi_AC_FreeAll(void);
static void DWCi_AC_SetPhase(u8 state);
static void Free_Disused(void);
static int CheckDuplicate(void);

BOOL DWC_AC_Create (DWCACConfig * config)
{
    ACHOLD * hold;
    ACWORK * work;
    DWCNetcheckParam * funcs;
    s32 result;

    sHold = config->alloc(DWC_AC_WORK_MAIN, sizeof(ACHOLD));
    MI_CpuClear32(sHold, sizeof(ACHOLD));
    hold = sHold;
    hold->alloc = config->alloc;
    hold->free = config->free;
    hold->phase = 1;
    hold->endSequence = 1;
    hold->allocState = DWC_AC_WORK_MAIN;
    sWork = DWCi_AC_Alloc(DWC_AC_WORK_SEARCH, sizeof(ACWORK));
    sWcmWork = DWCi_AC_Alloc(DWC_AC_WORK_WCM, WCM_WORK_SIZE);
    sSocConfig = DWCi_AC_Alloc(DWC_AC_WORK_SOC_CONFIG, 0x58);
    sMemFuncs = DWCi_AC_Alloc(DWC_AC_WORK_MEMFUNCS, sizeof(DWCNetcheckParam));
    MI_CpuClear32(sWork, sizeof(ACWORK));
    MI_CpuClear32(sWcmWork, WCM_WORK_SIZE);
    MI_CpuClear32(sSocConfig, 0x58);
    MI_CpuClear32(sMemFuncs, sizeof(DWCNetcheckParam));
    work = sWork;
    work->dmaNo = config->dmaNo;
    work->radioOn = config->powerMode;
    funcs = sMemFuncs;
    funcs->alloc = config->alloc;
    funcs->free = config->free;
    funcs->bmworkarea = NULL;
    work->mode = config->option.connectType;
    work->skipConnectionTest = config->option.skipNetCheck;
    DWCi_BM_GetApInfo(work->userInfo);
    result = WCM_Init(sWcmWork, WCM_WORK_SIZE);
    if (result == WCM_RESULT_FAILURE || result >= WCM_RESULT_REJECT) {
        DWCi_AC_FreeAll();
        return FALSE;
    }
    return TRUE;
}

int DWC_AC_Process (void)
{
    u8 state = DWCi_AC_GetPhase();
    int result;

    if (state == 1) {
        state = DWCi_AC_Start();
    } else if (state < 7) {
        OSIntrMode enabled = OS_DisableInterrupts();

        state = DWCi_AC_SearchAP();
        DWCi_AC_SetPhase(state);
        (void)OS_RestoreInterrupts(enabled);
    } else if (state < 9) {
        state = DWCi_AC_ConnectAP();
    } else if (state < 10) {
        state = DWCi_AC_ConnectRetryAP();
    } else if (state < 16) {
        state = DWCi_AC_ConnectTest();
    } else if (state == 17) {
        state = DWCi_AC_Error();
    }
    DWCi_AC_SetPhase(state);
    if (state == 16) {
        result = CheckDuplicate();
        Free_Disused();
        return result;
    }
    if (state != 18) {
        return 0;
    }
    Free_Disused();
    return -1;
}

int DWC_AC_GetStatus (void)
{
    u8 state = DWCi_AC_GetPhase();

    if (state <= 1) {
        return DWC_AC_STATE_NULL;
    }
    if (state < 7) {
        return DWC_AC_STATE_SEARCH;
    }
    if (state == 9) {
        return DWC_AC_STATE_RETRY;
    }
    if (state < 10) {
        return DWC_AC_STATE_CONNECT;
    }
    if (state == 11) {
        return DWC_AC_STATE_RETRY;
    }
    if (state < 16) {
        return DWC_AC_STATE_TEST;
    }
    if (state == 16) {
        return DWC_AC_STATE_COMPLETE;
    }
    if (state == 17) {
        return DWC_AC_STATE_RETRY;
    }
    return DWCi_AC_GetResult();
}

u8 DWC_AC_GetApType (void)
{
    u8 type = DWC_AC_AP_TYPE_FALSE;
    u8 state = DWCi_AC_GetPhase();

    if (state >= 10 && state <= 16) {
        type = sHold->type;
    }
    return type;
}

BOOL DWC_AC_Destroy (void)
{
    u8 state = DWCi_AC_GetPhase();

    if (state == 0 || state == 18) {
        DWCi_AC_FreeAll();
        return TRUE;
    }
    DWCi_AC_CloseNetwork(&state);
    DWCi_AC_SetPhase(state);
    return FALSE;
}

void DWCi_AC_InsertApInfo (int index, const void * setting)
{
    ACWORK * work = DWCi_AC_GetMemPtr(DWC_AC_WORK_SEARCH);

    MI_CpuCopy32(setting, &work->userInfo[index], sizeof(DWCBMApInfo));
}

static void * DWCi_AC_Alloc (u32 flag, s32 size)
{
    ACHOLD * hold = DWCi_AC_GetMemPtr(DWC_AC_WORK_MAIN);

    if (hold->allocState & flag) {
        return NULL;
    }
    hold->allocState |= flag;
    return hold->alloc(flag, size);
}

static void DWCi_AC_Free (u32 flag, void * block, s32 size)
{
    ACHOLD * hold = DWCi_AC_GetMemPtr(DWC_AC_WORK_MAIN);

    if (!(hold->allocState & flag)) {
        return;
    }
    hold->allocState &= ~flag;
    hold->free(flag, block, size);
}

static void DWCi_AC_FreeAll (void)
{
    ACHOLD * hold = DWCi_AC_GetMemPtr(DWC_AC_WORK_MAIN);

    if (hold->allocState & DWC_AC_WORK_SEARCH) {
        void * block = DWCi_AC_GetMemPtr(DWC_AC_WORK_SEARCH);

        hold->allocState &= ~DWC_AC_WORK_SEARCH;
        hold->free(DWC_AC_WORK_SEARCH, block, sizeof(ACWORK));
    }
    if (hold->allocState & DWC_AC_WORK_MEMFUNCS) {
        void * block = DWCi_AC_GetMemPtr(DWC_AC_WORK_MEMFUNCS);

        hold->allocState &= ~DWC_AC_WORK_MEMFUNCS;
        hold->free(DWC_AC_WORK_MEMFUNCS, block, sizeof(DWCNetcheckParam));
    }
    if (hold->allocState & DWC_AC_WORK_SOC_CONFIG) {
        void * block = DWCi_AC_GetMemPtr(DWC_AC_WORK_SOC_CONFIG);

        hold->allocState &= ~DWC_AC_WORK_SOC_CONFIG;
        hold->free(DWC_AC_WORK_SOC_CONFIG, block, 0x58);
    }
    if (hold->allocState & DWC_AC_WORK_WCM) {
        void * block = DWCi_AC_GetMemPtr(DWC_AC_WORK_WCM);

        hold->allocState &= ~DWC_AC_WORK_WCM;
        hold->free(DWC_AC_WORK_WCM, block, WCM_WORK_SIZE);
    }
    if (hold->allocState & DWC_AC_WORK_MAIN) {
        hold->allocState &= ~DWC_AC_WORK_MAIN;
        hold->free(DWC_AC_WORK_MAIN, hold, sizeof(ACHOLD));
    }
}

void * DWCi_AC_GetMemPtr (u32 flag)
{
    if (flag & DWC_AC_WORK_MAIN) {
        return sHold;
    }
    if (flag & DWC_AC_WORK_WCM) {
        return sWcmWork;
    }
    if (flag & DWC_AC_WORK_SOC_CONFIG) {
        return sSocConfig;
    }
    if (flag & DWC_AC_WORK_MEMFUNCS) {
        return sMemFuncs;
    }
    if (flag & DWC_AC_WORK_SEARCH) {
        return sWork;
    }
    return NULL;
}

/* endSequence is the highest state so far; the type and the result of the access point are noted with it */
static void DWCi_AC_SetPhase (u8 state)
{
    ACHOLD * hold = DWCi_AC_GetMemPtr(DWC_AC_WORK_MAIN);
    ACWORK * work = DWCi_AC_GetMemPtr(DWC_AC_WORK_SEARCH);

    hold->phase = state;
    if (state >= 16) {
        return;
    }
    if (state > hold->endSequence) {
        hold->endSequence = state;
        if (state > 7) {
            hold->endType = DWCi_ConvConnectAPType(work->connectApType);
            hold->endState = work->findList[work->connectNo].state;
        }
    }
}

u8 DWCi_AC_GetPhase (void)
{
    return sHold->phase;
}

void DWCi_AC_SetError (s32 error)
{
    ACHOLD * hold = DWCi_AC_GetMemPtr(DWC_AC_WORK_MAIN);

    hold->error = error;
    hold->phaseError = DWCi_AC_GetPhase();
}

s32 DWCi_AC_GetError (void)
{
    return sHold->error;
}

void DWCi_AC_SetApType (u8 id)
{
    sHold->type = DWCi_ConvConnectAPType(id);
}

/* 0 to 2 the three settings, 3 to 5 the same with their second key: both have the types 0 to 2 */
u8 DWCi_ConvConnectAPType (u8 id)
{
    if (id > 2) {
        id -= 3;
    }
    return id;
}

/* the two blocks that only the search and the connection use */
static void Free_Disused (void)
{
    DWCi_AC_Free(DWC_AC_WORK_MEMFUNCS, sMemFuncs, sizeof(DWCNetcheckParam));
    DWCi_AC_Free(DWC_AC_WORK_SEARCH, sWork, sizeof(ACWORK));
}

/* 2 if another access point of the settings looks like the one that is connected.
 * BUG: strncmp compares the BSSIDs, over the length of the SSID, and stops at a zero byte (02093A3C to 02093A50) */
static int CheckDuplicate (void)
{
    ACWORK * work;
    const char * name;
    u8 i;
    u8 selected;
    u8 count;

    work = sWork;
    selected = work->connectNo;
    name = (const char *)work->bssDesc[selected].bssid;
    if (work->connectApType >= 6) {
        return 1;
    }
    count = work->candidateCount;
    for (i = 0; i < count; i++) {
        if (i != selected && work->findList[i].type < 6) {
            if (strncmp(name, (const char *)work->bssDesc[i].bssid, work->bssDesc[i].ssidLength) == 0) {
                return 2;
            }
        }
    }
    return 1;
}
