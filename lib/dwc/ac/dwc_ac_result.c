/* dwc_ac_result of the DWC library (NitroDWC): the end of a failed automatic connection: state 17 takes the network down, then the
 * error that was noted becomes the code that the game shows (its negative value, 50000 to 53299).
 * Public code: pokeheartgold, lib/NitroDWC/src/ap_connect_control.c; types, names and the borders of the file after pokebw2,
 * lib/dwc/src/ac/dwc_ac_result.c (both newer versions). Changed by hand, after the ROM and our own matched C
 * (src/arm9/func_<address>.c): GetNotFoundInet 02094F44: older version, form of pokebw2 without the type given from outside. */
#include <ac/dwc_ac_internal.h>

static s32 GetProgramaError(s32 error);
static s32 GetIrregularError(void);
static s32 GetNotFoundAP(const ACHOLD * hold);
static s32 GetNotFoundInet(const ACHOLD * hold);

u8 DWCi_AC_Error (void)
{
    ACHOLD * hold = DWCi_AC_GetMemPtr(DWC_AC_WORK_MAIN);

    if (DWCi_AC_CloseNetwork(&hold->phaseError) == TRUE) {
        return 18;
    }
    return 17;
}

s32 DWCi_AC_GetResult (void)
{
    ACHOLD * hold = DWCi_AC_GetMemPtr(DWC_AC_WORK_MAIN);
    s32 error = DWCi_AC_GetError();

    if (error < 4) {
        return GetProgramaError(error);
    }
    if (error < 5) {
        return GetIrregularError();
    }
    if (error == 5) {
        return GetNotFoundAP(hold);
    }
    return GetNotFoundInet(hold);
}

static s32 GetProgramaError (s32 error)
{
    switch (error) {
    case 1:
        return DWC_AC_STATE_ERROR_START_UP;
    case 0:
        return DWC_AC_STATE_ERROR_FATAL;
    case 2:
        return DWC_AC_STATE_ERROR_SOCKET_START;
    case 3:
        return DWC_AC_STATE_ERROR_NETCHECK_CREATE;
    }
    return 0;
}

static s32 GetIrregularError (void)
{
    return DWC_AC_STATE_ERROR_IRREGULAR;
}

/* the search has seen no access point at all, or none that it could use */
static s32 GetNotFoundAP (const ACHOLD * hold)
{
    return hold->findAP == 0 ? -50099 : -51099;
}

/* by the state that the connection reached, and the type of the access point */
static s32 GetNotFoundInet (const ACHOLD * hold)
{
    s32 code;

    if (hold->endSequence < 10) {
        if (hold->endState == 3) {
            code = -51100 - hold->endType;
        } else if (hold->endState == 4) {
            code = -51200 - hold->endType;
        } else {
            code = -51300 - hold->endType;
        }
    } else if (hold->endSequence < 13) {
        code = -52000 - hold->endType;
    } else {
        code = hold->errorTest;
        if (code == 0) {
            code = -50000 - hold->endType;
        } else if (code == -1) {
            code = -52100 - hold->endType;
        } else if (code == -2) {
            code = -52200 - hold->endType;
        } else if (code == -3) {
            code = -52300 - hold->endType;
        } else if (code == -4) {
            code = -53000 - hold->endType;
        } else if (code == -5) {
            code = -53100 - hold->endType;
        } else if (code == -6) {
            code = -53200 - hold->endType;
        }
    }
    return code;
}
