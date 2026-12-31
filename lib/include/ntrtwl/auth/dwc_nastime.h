#ifndef DWC_NASTIME_H_
#define DWC_NASTIME_H_

/* How far the clock of the console is from the time of the authentication server (dwc_nastime.c). Our own header: ntrtwl declares the
 * two variables in dwc_nasfunc.c; name of the function after pokebw2, lib/dwc/include/dwc/nastime.h. */
#include <nitro.h>

#ifdef __cplusplus
extern "C" {
#endif

extern BOOL DWCnastimediffvalid;
extern s64 DWCnastimediff;

BOOL DWC_Auth_SetNasTimeDiff(const char * dateHeader);

#ifdef __cplusplus
}
#endif

#endif
