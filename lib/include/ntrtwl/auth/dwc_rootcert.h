#ifndef DWC_ROOTCERT_H_
#define DWC_ROOTCERT_H_

/* The root certificates that the HTTPS connections accept, one file each (dwc_rootcert_*.c). Our own header: ntrtwl has none; names
 * after pokebw2, lib/dwc/include/dwc/nasfunc.h. */
#include <nitroWiFi.h>

#ifdef __cplusplus
extern "C" {
#endif

extern CPSCaInfo DWCi_RootCertGlobalSign;
extern CPSCaInfo DWCi_RootCertBaltimoreCyberTrust;
extern CPSCaInfo DWCi_RootCertGteCyberTrustGlobal;
extern CPSCaInfo DWCi_RootCertGteCyberTrust;
extern CPSCaInfo DWCi_RootCertNintendo;
extern CPSCaInfo DWCi_RootCertThawtePremiumServer;
extern CPSCaInfo DWCi_RootCertThawteServer;
extern CPSCaInfo DWCi_RootCertVeriSignClass3G2;
extern CPSCaInfo DWCi_RootCertVeriSignClass3G3;
extern CPSCaInfo DWCi_RootCertVeriSignClass3;
extern CPSCaInfo DWCi_RootCertRsaSecureServer;

#ifdef __cplusplus
}
#endif

#endif
