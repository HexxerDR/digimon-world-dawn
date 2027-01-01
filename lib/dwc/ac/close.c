/* dwc_ac_cleanup of the DWC library (NitroDWC): takes the automatic connection down, one step per call: the test of the connection,
 * the sockets, then the wireless manager.
 * Public code: pokeheartgold, lib/NitroDWC/src/ap_connect_control.c, except DisConnectAP 02094E20, which lists the states in between
 * too (our own C); types, names and the borders of the file after pokebw2, lib/dwc/src/ac/dwc_ac_cleanup.c (both newer versions).
 * Changed by hand: names of the constants. */
#include <ac/dwc_ac_internal.h>

static s32 DisConnectAP(void);
static BOOL CloseSocket(void);

/* state is the one in which the connection failed or was ended; TRUE when all is down (0) or cannot be taken down (18) */
BOOL DWCi_AC_CloseNetwork (u8 * state)
{
    if (*state <= 10) {
        s32 result = DisConnectAP();

        if (result == 1) {
            *state = 0;
            return TRUE;
        }
        if (result == -1) {
            *state = 18;
            return TRUE;
        }
    } else if (*state == 14) {
        DWC_Netcheck_Abort();
        DWC_Netcheck_Destroy();
        *state = 12;
    } else if (*state < 18) {
        if (CloseSocket() == TRUE) {
            *state = 10;
        }
    }
    return FALSE;
}

static s32 DisConnectAP (void)
{
    switch (WCM_GetPhase()) {
    case WCM_PHASE_NULL:
        return 1;
    case WCM_PHASE_WAIT:
        WCM_Finish();
        break;
    case WCM_PHASE_WAIT_TO_IDLE:
    case WCM_PHASE_IDLE_TO_WAIT:
    case WCM_PHASE_IDLE_TO_SEARCH:
    case WCM_PHASE_SEARCH_TO_IDLE:
    case WCM_PHASE_IDLE_TO_DCF:
    case WCM_PHASE_DCF_TO_IDLE:
        break;
    case WCM_PHASE_IDLE:
        WCM_CleanupAsync();
        break;
    case WCM_PHASE_SEARCH:
        WCM_EndSearchAsync();
        break;
    case WCM_PHASE_DCF:
        WCM_DisconnectAsync();
        break;
    case WCM_PHASE_IRREGULAR:
        WCM_TerminateAsync();
        break;
    case WCM_PHASE_FATAL_ERROR:
        DWCi_AC_SetError(0);
        return -1;
    }
    return 0;
}

static BOOL CloseSocket (void)
{
    int result;

    if (SOCL_CalmDown()) {
        return FALSE;
    }
    result = SOC_Cleanup();
    return (result == 0 || result == SOC_ENETRESET) ? TRUE : FALSE;
}
