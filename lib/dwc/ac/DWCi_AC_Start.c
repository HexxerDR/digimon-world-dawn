/* DWCi_AC_Start of the DWC library (NitroDWC, ac): starts the wireless manager. A file of its own: it stands between the search and the
 * test of the connection here and in hgss, although the functions inside the files stand in reverse order here.
 * Our own C; types and names after pokebw2, lib/dwc/src/ac/dwc_ac_soc.c. */
#include <ac/dwc_ac_internal.h>

u8 DWCi_AC_Start (void)
{
    s32 phase = WCM_GetPhase();
    ACWORK * work = DWCi_AC_GetMemPtr(DWC_AC_WORK_SEARCH);
    WCMConfig config;
    s32 result;

    switch (phase) {
    case WCM_PHASE_WAIT:
        config.dmano = work->dmaNo;
        config.pbdbuffer = NULL;
        config.nbdbuffer = 0;
        config.nbdmode = 0;
        DWCi_AC_MakeSearchList(0);
        result = WCM_StartupAsync(&config, DWCi_AC_CallBackWCM);
        if (result == 1 || result >= 4) {
            DWCi_AC_SetError(1);
            return 17;
        }
        break;
    default:
        return 1;
    }
    return 2;
}
