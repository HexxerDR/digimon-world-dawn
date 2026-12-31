#ifndef DWC_CAL_H_
#define DWC_CAL_H_

/* What a request tells the authentication server about the player, the console and the access point (dwc_cal.c). Our own header:
 * ntrtwl has none for this file; names after pokebw2, lib/dwc/include/dwc/nasfunc.h, layout after the ROM (020987D0). */
#include <nitro.h>

#include "dwc_http.h"
#include "bm/dwc_backup.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
    char userid[13 + 1];
    char passwd[6 + 1];
    char gamecd[4 + 1];
    char makercd[2 + 1];
    char unitcd[1 + 1];
    char macadr[12 + 1];
    char lang[2 + 1];
    char birth[4 + 1];
    char devtime[12 + 1];
    char bssid[12 + 1];
    char ssid[32 + 1];
    char apinfo[14 + 1];
    u16 devname[10 + 1];
} DWCCalInfo;

BOOL DWC_Auth_GetCalInfoFromNVRAM(DWCCalInfo * info);
BOOL DWC_Auth_GetCalInfoFromWiFiInfo(DWCCalInfo * info, const DWCWiFiInfo * user);
BOOL DWC_Auth_SetCalInfoToHttp(DWCHttp * http, DWCCalInfo * info, BOOL sendSsid);

#ifdef __cplusplus
}
#endif

#endif
