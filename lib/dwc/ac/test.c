/* dwc_ac_soc of the DWC library (NitroDWC): the sockets over the connection to an access point: starts them, waits for the address, runs
 * the test of the connection, or takes them down again.
 * Our own C, except 02095FDC, 02096030, 02096144, 02096250 (public code of hgss, lib/NitroDWC/src/ap_connect.c). Types and names after
 * pokebw2, lib/dwc/src/ac/dwc_ac_soc.c, which also gives the file its name. */
#include <ac/dwc_ac_internal.h>
#include <auth/dwc_netcheck.h>

static u8 ConnectTestStart(ACWORK * work);
static u8 GetIPAddress(ACWORK * work);
static u8 ConnectTestCreate(void);
static u8 ConnectTestProcess(ACWORK * work);
static u8 ConnectTestEnd(ACWORK * work);
static u8 ConnectTestRetry(void);
static void MakeSOCConfig(ACHOLD * main, ACWORK * work, SOCConfig * config);
static u32 ConvAddress(const u8 * address);
static u32 ConvNetMask(u8 bits);
static void CheckSetDNS(ACWORK * work);

static char DWC_AC_HOST_NAME[] = "NINTENDO-DS";

static const SOCConfig DWC_AC_SOC_CONFIG = {
    SOC_VENDOR_NINTENDO, SOC_VERSION, NULL, NULL, SOC_FLAG_DHCP, { 0 }, { 0 }, { 0 }, { 0 }, { 0 },
    0x1000, 0x1000, 0, 0, 0, NULL, NULL, NULL, DWC_AC_HOST_NAME, 4, 0, 0
};

u8 DWCi_AC_ConnectTest (void)
{
    u8 state = DWCi_AC_GetPhase();
    ACWORK * work = DWCi_AC_GetMemPtr(DWC_AC_WORK_SEARCH);

    if (WCM_GetPhase() == WCM_PHASE_DCF) {
        switch (state) {
        case 10:
            state = ConnectTestStart(work);
            break;
        case 12:
            state = GetIPAddress(work);
            break;
        case 13:
            state = ConnectTestCreate();
            break;
        case 14:
            state = ConnectTestProcess(work);
            break;
        case 15:
            state = ConnectTestEnd(work);
            break;
        case 11:
            state = ConnectTestRetry();
            break;
        }
    } else {
        switch (state) {
        case 15:
            state = ConnectTestEnd(work);
            break;
        case 11:
            state = ConnectTestRetry();
            break;
        case 14:
            DWC_Netcheck_Abort();
            DWC_Netcheck_Destroy();
        default:
            work->findList[work->connectNo].state = 2;
            state = 11;
            break;
        }
    }
    return state;
}

static u8 ConnectTestStart (ACWORK * work)
{
    ACHOLD * main = DWCi_AC_GetMemPtr(DWC_AC_WORK_MAIN);
    SOCConfig * config = DWCi_AC_GetMemPtr(DWC_AC_WORK_SOC_CONFIG);

    MakeSOCConfig(main, work, config);
    SOCL_SetYieldWait(4);
    if (SOC_Startup(config) == 0) {
        return 12;
    }
    DWCi_AC_SetError(2);
    return 17;
}

/* The wait is written as in the other wait states of the library (dwc_ac_search.c, 02095684): "time is over" inside the if, the same state
 * again last. With "return 12" first, as in hgss and pokebw2, this compiler makes the last lines conditional; the ROM does not. */
static u8 GetIPAddress (ACWORK * work)
{
    if (SOC_GetHostID() != 0) {
        CheckSetDNS(work);
        if (work->skipConnectionTest == 1) {
            return 15;
        }
        return 13;
    }
    if (OS_TicksToSeconds(OS_GetTick() - work->timeOut) >= 10) {
        work->findList[work->connectNo].state = 1;
        return 11;
    }
    return 12;
}

static u8 ConnectTestCreate (void)
{
    if (DWC_Netcheck_Create(DWCi_AC_GetMemPtr(DWC_AC_WORK_MEMFUNCS)) == DWCNETCHECK_E_NOERR) {
        return 14;
    }
    DWCi_AC_SetError(3);
    return 17;
}

static u8 ConnectTestProcess (ACWORK * work)
{
    ACHOLD * main = DWCi_AC_GetMemPtr(DWC_AC_WORK_MAIN);
    DWCNetcheckError status = DWC_Netcheck_GetError();

    if (status != DWCNETCHECK_E_NOERR) {
        if (main->endType == DWCi_ConvConnectAPType(work->connectApType)) {
            main->errorTest = DWC_Netcheck_GetReturnCode();
        }
        DWC_Netcheck_Destroy();
        if (status == DWCNETCHECK_E_NETAVAIL) {
            return 15;
        }
        work->findList[work->connectNo].state = 1;
        return 11;
    }
    return 14;
}

static u8 ConnectTestEnd (ACWORK * work)
{
    DWCi_AC_SetApType(work->connectApType);
    return 16;
}

static u8 ConnectTestRetry (void)
{
    int result;

    if (SOCL_CalmDown()) {
        return 11;
    }
    result = SOC_Cleanup();
    if (result == 0 || result == SOC_ENETRESET) {
        return 9;
    }
    return 11;
}

static void MakeSOCConfig (ACHOLD * main, ACWORK * work, SOCConfig * config)
{
    DWCMemPage * setting;

    MI_CpuCopy8(&DWC_AC_SOC_CONFIG, config, sizeof(SOCConfig));
    config->alloc = main->alloc;
    config->free = main->free;
    if (work->connectApType >= 6) {
        return;
    }
    setting = &work->userInfo[DWCi_ConvConnectAPType(work->connectApType)];
    if (setting->ap.ip[0] != 0) {
        config->flag = 0;
        config->addr.addr = ConvAddress(setting->ap.ip);
        config->netmask.addr = ConvNetMask(setting->ap.netmask);
        config->router.addr = ConvAddress(setting->ap.gateway);
        config->dns1.addr = ConvAddress(setting->ap.dns[0]);
        config->dns2.addr = ConvAddress(setting->ap.dns[1]);
    } else {
        config->flag = SOC_FLAG_DHCP;
        config->addr.addr = 0;
        config->netmask.addr = 0;
        config->router.addr = 0;
        config->dns1.addr = 0;
        config->dns2.addr = 0;
    }
}

static u32 ConvAddress (const u8 * address)
{
    u32 value = 0;

    value |= address[0] << 24;
    value |= address[1] << 16;
    value |= address[2] << 8;
    value |= address[3];
    return SOC_HtoNl(value);
}

static u32 ConvNetMask (u8 bits)
{
    int i;
    int count = 32 - bits;
    u32 mask = 0xffffffff;

    for (i = 0; i < count; i++) {
        mask <<= 1;
    }
    return SOC_HtoNl(mask);
}

static void CheckSetDNS (ACWORK * work)
{
    DWCMemPage * setting;
    int sum;
    SOCInAddr dns[2];

    if (work->connectApType < 6) {
        setting = &work->userInfo[DWCi_ConvConnectAPType(work->connectApType)];
    } else {
        return;
    }
    sum = setting->ap.dns[0][0] + setting->ap.dns[0][1] + setting->ap.dns[0][2] + setting->ap.dns[0][3];
    if (setting->ap.ip[0] != 0) {
        return;
    }
    if (sum == 0) {
        return;
    }
    dns[0].addr = ConvAddress(setting->ap.dns[0]);
    dns[1].addr = ConvAddress(setting->ap.dns[1]);
    SOC_SetResolver(&dns[0], &dns[1]);
}
