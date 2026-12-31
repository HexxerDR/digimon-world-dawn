#ifndef OV03_W5LO4_H
#define OV03_W5LO4_H
/* Wi-Fi setup screen (ov03, Nintendo's DWC utility): what scenesetrakubutton.c to scenesetsearch.c (0x0223ED1C to 0x0224045C) and
   scenesettest.c to screen.c (0x02241B5C to 0x022434BC) need beyond ov03_util.h (w5lo4). OUR OWN header, not copied: from
   our matched definitions and the ROM. Names in the comments as in pokebw2, lib/dwcutilui (a newer version). Lines that ov03_w5lo3.h
   has too are the same there. */
#include "types.h"
#include "ov03_util.h"

/* anime.c */
void func_ov03_0222F198(void); /* DWCi_ANIMElEnd */
void func_ov03_0222F1D8(s32 variant); /* DWCi_ANIMElInitEx */

/* sound.c */
void func_ov03_02244D2C(void); /* DWCi_SNDlStop */

/* the scenes: each is handed to 02233B00 */
void func_ov03_0223A11C(void); /* DWCi_SceneSetApList */
void func_ov03_0223C314(void); /* DWCi_SceneSetError */
void func_ov03_0223E890(void); /* scenesetlist.c: the settings of the connection */
void func_ov03_0223F18C(void); /* DWCi_SceneSetRakuButton */
void func_ov03_0223F69C(void); /* DWCi_SceneSetRakuButton1 */
void func_ov03_0223F928(void); /* DWCi_SceneSetRakuComplete */
void func_ov03_0223FE3C(void); /* DWCi_SceneSetRakuReady */
void func_ov03_022403E4(void); /* DWCi_SceneSetSearch */
void func_ov03_02241A08(void); /* DWCi_SceneSetSelectWay */
void func_ov03_02241F0C(void); /* DWCi_SceneSetTest */
void func_ov03_02242248(void); /* DWCi_SceneSetTestCompletet (sic) */
void func_ov03_022424C0(void); /* DWCi_SceneSetTestConfirm */
void func_ov03_02242748(void); /* DWCi_SceneSetUsbComplete */
void func_ov03_02242B60(void); /* DWCi_SceneSetUsbReady */
void func_ov03_022431E0(void); /* DWCi_SceneSetUsbReady1 */

/* sceneseterror.c */
void func_ov03_0223BC00(s32 code); /* DWCi_SetErrorCode */

/* screen.c */
void func_ov03_022432C4(const void *palette); /* DWCi_SCREENlSetPalette: all of the main screen's BG palettes */
void func_ov03_022433BC(const u16 *src, s32 offset, s32 width, s32 rows); /* DWCi_SCREENlCopy */
void func_ov03_02243414(void); /* DWCi_SCREENlRenew */
void func_ov03_0224342C(void); /* DWCi_SCREENlEnd */
void func_ov03_0224345C(const void *screen); /* DWCi_SCREENlInit: copies 0x600 bytes */

/* search.c: an access point that the scan found */
enum { OV03_AP_OPEN, OV03_AP_WEP, OV03_AP_WPA /* the utility cannot set this one */ };

typedef struct {
    u8 ssid[0x20];
    u8 bssid[6]; /* 0x20 */
    u16 linkLevel; /* 0x26 */
    u8 security; /* 0x28 */
} Ov03ApEntry;

s32 func_ov03_02243E80(Ov03ApEntry **entries); /* DWCi_SEARCHlGetApInfo: their number */
BOOL func_ov03_02243EE0(void); /* DWCi_SEARCHlStop: TRUE once it has stopped */
BOOL func_ov03_02243FD0(void); /* DWCi_SEARCHlBegin */
void func_ov03_022440B4(void); /* DWCi_SEARCHlEnd */
void func_ov03_022440F0(void); /* DWCi_SEARCHlInit */

/* setting.c: a page of the console's Wi-Fi settings, as far as it is known here */
typedef struct {
    u8 connection[0xf0];
    u8 wifi[0xe]; /* 0xf0: the packed Wi-Fi ID */
    u8 unkFE[2];
} Ov03SettingsPage;

Ov03SettingsPage *func_ov03_02244440(void); /* DWCi_SETTINGlGetMemMap */
void func_ov03_02244680(void); /* DWCi_SETTINGlSet */
void func_ov03_02244768(s32 index); /* DWCi_SETTINGlSetSetting */

/* step.c */
BOOL func_ov03_02244F18(void); /* DWCi_STEPlIsEnd */
void func_ov03_0224544C(void); /* DWCi_STEPlEnd */

/* usbap.c: the search for the Nintendo Wi-Fi USB Connector; what the callback is told */
enum { OV03_USB_NONE, OV03_USB_FOUND, OV03_USB_SEVERAL, OV03_USB_FAILED };
typedef void (*Ov03UsbCallback)(s32 result);

void func_ov03_02245EE8(Ov03UsbCallback callback); /* DWCi_USBAPlSetCallback */
BOOL func_ov03_02245F00(void); /* DWCi_USBAPlEnd */
BOOL func_ov03_02246038(Ov03UsbCallback callback); /* DWCi_USBAPlBegin */

/* dwc_ac.h, DWCACConfig: what the automatic connection is started with */
typedef struct {
    void *(*alloc)(u32 name, s32 size);
    void (*free)(u32 name, void *p, s32 size);
    u8 dma; /* 0x08 */
    u8 powerMode;
    u8 mode; /* 0x0a: 1 to 3 = this connection only, 4 = the USB connector */
    u8 unk0B;
} Ov03AcConfig;

/* Library functions in arm9 */
void sub_02093dbc(s32 index, const void *setting); /* DWCi_AC_InsertApInfo */
BOOL sub_02093df0(void); /* DWC_AC_Destroy */
s32 sub_02093e70(void); /* DWC_AC_GetStatus */
s32 sub_02093f08(void); /* DWC_AC_Process: 0 = still running, above it = connected */
BOOL sub_02093fe8(Ov03AcConfig *config); /* DWC_AC_Create */
const void *sub_020a8dcc(void); /* DWCi_BACKUPlGetWifi */

/* The SDK's PAD_DetectFold (nitro/pad.h), under a name of ours: the button word that the arm7 writes, bit 15 = closed */
static inline BOOL Ov03DetectFold(void)
{
    return (*(u16 *)0x027FFFA8 & 0x8000) >> 15;
}

#endif
