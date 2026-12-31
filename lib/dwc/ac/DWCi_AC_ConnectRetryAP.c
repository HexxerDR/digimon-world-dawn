/* DWCi_AC_ConnectRetryAP of the DWC library (NitroDWC, ac): the end of the connection to an access point: brings the wireless manager
 * back to idle and goes on with the search. A file of its own: it stands between dwc_ac_aplist and the search here and in hgss, although
 * the functions inside the files stand in reverse order here.
 * Our own C; types and names after pokebw2, lib/dwc/src/ac/dwc_ac_search.c. */
#include <ac/dwc_ac_internal.h>

u8 DWCi_AC_ConnectRetryAP (void)
{
    ACWORK * work = DWCi_AC_GetMemPtr(DWC_AC_WORK_SEARCH);
    u8 state = 9;

    switch (WCM_GetPhase()) {
    case WCM_PHASE_IDLE:
        state = work->resumeState;
        if (work->sameSsid == 1) {
            work->findList[work->connectNo].state = 0;
            state = 7;
        } else if (state >= 3 && state <= 5) {
            DWCi_AC_SearchReStart(state);
        }
        break;
    case WCM_PHASE_SEARCH:
        WCM_EndSearchAsync();
        break;
    case WCM_PHASE_DCF:
        WCM_DisconnectAsync();
        break;
    case WCM_PHASE_IRREGULAR:
        WCM_TerminateAsync();
        DWCi_AC_SetError(4);
        state = 17;
        break;
    case WCM_PHASE_FATAL_ERROR:
        DWCi_AC_SetError(0);
        state = 17;
        break;
    }
    return state;
}
