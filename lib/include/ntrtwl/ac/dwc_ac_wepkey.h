#ifndef DWC_AC_WEPKEY_H_
#define DWC_AC_WEPKEY_H_

/* The keys of Nintendo's own access points (dwc_ac_wepkey.c). Our own header: ntrtwl has none; names after pokebw2,
 * lib/dwc/src/ac/dwc_ac_wepkey.c. */
#include <nitro.h>

#ifdef __cplusplus
extern "C" {
#endif

BOOL DWCi_AC_CheckNintendoShopAP(const u8 * ssid);
void DWCi_AC_GetNintendoShopWepKey(const u8 * ssid, u8 * key);
void DWCi_AC_GetPostalCode(const u8 * ssid, u8 * spotInfo);
BOOL DWCi_AC_CheckNintendoUsbAP(const u8 * ssid);
void DWCi_AC_GetNintendoUSBWepKey(const u8 * ssid, u8 * key);

#ifdef __cplusplus
}
#endif

#endif
