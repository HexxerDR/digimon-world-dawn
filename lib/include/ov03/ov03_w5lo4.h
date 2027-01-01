#ifndef OV03_W5LO4_H
#define OV03_W5LO4_H
/* Wi-Fi setup screen (ov03, Nintendo's DWC utility): what scenesetrakubutton.c to scenesetsearch.c (0x0223ED1C to 0x0224045C) and
   scenesettest.c to screen.c (0x02241B5C to 0x022434BC) need beyond ov03_util.h (w5lo4). OUR OWN header, not copied: from
   our matched definitions and the ROM. Names in the comments as in pokebw2, lib/dwcutilui (a newer version). Lines that ov03_w5lo3.h
   has too are the same there. */
#include "types.h"
#include "ov03_util.h"

/* anime.c */
void DWCi_ANIMElEnd(void); /* DWCi_ANIMElEnd */
void DWCi_ANIMElInitEx(s32 variant); /* DWCi_ANIMElInitEx */

/* sound.c */
void DWCi_SNDlStop(void); /* DWCi_SNDlStop */

/* the scenes: each is handed to 02233B00 */
void DWCi_SceneSetApList(void); /* DWCi_SceneSetApList */
void DWCi_SceneSetError(void); /* DWCi_SceneSetError */
void DWCi_SceneSetList(void); /* scenesetlist.c: the settings of the connection */
void DWCi_SceneSetRakuButton(void); /* DWCi_SceneSetRakuButton */
void DWCi_SceneSetRakuButton1(void); /* DWCi_SceneSetRakuButton1 */
void DWCi_SceneSetRakuComplete(void); /* DWCi_SceneSetRakuComplete */
void DWCi_SceneSetRakuReady(void); /* DWCi_SceneSetRakuReady */
void DWCi_SceneSetSearch(void); /* DWCi_SceneSetSearch */
void DWCi_SceneSetSelectWay(void); /* DWCi_SceneSetSelectWay */
void DWCi_SceneSetTest(void); /* DWCi_SceneSetTest */
void DWCi_SceneSetTestCompletet(void); /* DWCi_SceneSetTestCompletet (sic) */
void DWCi_SceneSetTestConfirm(void); /* DWCi_SceneSetTestConfirm */
void DWCi_SceneSetUsbComplete(void); /* DWCi_SceneSetUsbComplete */
void DWCi_SceneSetUsbReady(void); /* DWCi_SceneSetUsbReady */
void DWCi_SceneSetUsbReady1(void); /* DWCi_SceneSetUsbReady1 */

/* sceneseterror.c */
void DWCi_SetErrorCode(s32 code); /* DWCi_SetErrorCode */

/* screen.c */
void DWCi_SCREENlSetPalette(const void *palette); /* DWCi_SCREENlSetPalette: all of the main screen's BG palettes */
void DWCi_SCREENlCopy(const u16 *src, s32 offset, s32 width, s32 rows); /* DWCi_SCREENlCopy */
void DWCi_SCREENlRenew(void); /* DWCi_SCREENlRenew */
void DWCi_SCREENlEnd(void); /* DWCi_SCREENlEnd */
void DWCi_SCREENlInit(const void *screen); /* DWCi_SCREENlInit: copies 0x600 bytes */

/* search.c: an access point that the scan found */
enum { OV03_AP_OPEN, OV03_AP_WEP, OV03_AP_WPA /* the utility cannot set this one */ };

typedef struct {
    u8 ssid[0x20];
    u8 bssid[6]; /* 0x20 */
    u16 linkLevel; /* 0x26 */
    u8 security; /* 0x28 */
} Ov03ApEntry;

s32 DWCi_SEARCHlGetApInfo(Ov03ApEntry **entries); /* DWCi_SEARCHlGetApInfo: their number */
BOOL DWCi_SEARCHlStop(void); /* DWCi_SEARCHlStop: TRUE once it has stopped */
BOOL DWCi_SEARCHlBegin(void); /* DWCi_SEARCHlBegin */
void DWCi_SEARCHlEnd(void); /* DWCi_SEARCHlEnd */
void DWCi_SEARCHlInit(void); /* DWCi_SEARCHlInit */

/* setting.c: a page of the console's Wi-Fi settings, as far as it is known here */
typedef struct {
    u8 connection[0xf0];
    u8 wifi[0xe]; /* 0xf0: the packed Wi-Fi ID */
    u8 crc[2];
} Ov03SettingsPage;

Ov03SettingsPage *DWCi_SETTINGlGetMemMap(void); /* DWCi_SETTINGlGetMemMap */
void DWCi_SETTINGlSet(void); /* DWCi_SETTINGlSet */
void DWCi_SETTINGlSetSetting(s32 index); /* DWCi_SETTINGlSetSetting */

/* step.c */
BOOL DWCi_STEPlIsEnd(void); /* DWCi_STEPlIsEnd */
void DWCi_STEPlEnd(void); /* DWCi_STEPlEnd */

/* usbap.c: the search for the Nintendo Wi-Fi USB Connector; what the callback is told */
enum { OV03_USB_NONE, OV03_USB_FOUND, OV03_USB_SEVERAL, OV03_USB_FAILED };
typedef void (*Ov03UsbCallback)(s32 result);

void DWCi_USBAPlSetCallback(Ov03UsbCallback callback); /* DWCi_USBAPlSetCallback */
BOOL DWCi_USBAPlEnd(void); /* DWCi_USBAPlEnd */
BOOL DWCi_USBAPlBegin(Ov03UsbCallback callback); /* DWCi_USBAPlBegin */

/* dwc_ac.h, DWCACConfig: what the automatic connection is started with */
typedef struct {
    void *(*alloc)(u32 name, s32 size);
    void (*free)(u32 name, void *p, s32 size);
    u8 dma; /* 0x08 */
    u8 powerMode;
    u8 mode; /* 0x0a: 1 to 3 = this connection only, 4 = the USB connector */
    u8 skipNetCheck;
} Ov03AcConfig;

/* Library functions in arm9 */
void DWCi_AC_InsertApInfo(s32 index, const void *setting); /* DWCi_AC_InsertApInfo */
BOOL DWC_AC_Destroy(void); /* DWC_AC_Destroy */
s32 DWC_AC_GetStatus(void); /* DWC_AC_GetStatus */
s32 DWC_AC_Process(void); /* DWC_AC_Process: 0 = still running, above it = connected */
BOOL DWC_AC_Create(Ov03AcConfig *config); /* DWC_AC_Create */
const void *DWCi_BACKUPlGetWifi(void); /* DWCi_BACKUPlGetWifi */

/* The SDK's PAD_DetectFold (nitro/pad.h), under a name of ours: the button word that the arm7 writes, bit 15 = closed */
static inline BOOL Ov03DetectFold(void)
{
    return (*(u16 *)0x027FFFA8 & 0x8000) >> 15;
}

#endif
