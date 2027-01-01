#ifndef OV03_W5LO3_H
#define OV03_W5LO3_H
/* Wi-Fi setup screen (ov03, Nintendo's DWC utility): what sceneoptmovcomm.c to scenesetaplist.c (0x022365E0 to 0x0223A204) need
   beyond ov03_util.h (w5lo3). OUR OWN header, not copied: from our matched definitions and the ROM. Names in the
   comments as in pokebw2, lib/dwcutilui (a newer version). */
#include "types.h"
#include "ov03_util.h"

/* anime.c */
void DWCi_ANIMElEnd(void); /* DWCi_ANIMElEnd */
void DWCi_ANIMElInitEx(s32 variant); /* DWCi_ANIMElInitEx */

/* sound.c */
void DWCi_SNDlStop(void); /* DWCi_SNDlStop */

/* the scenes: each is handed to 02233B00 */
void DWCi_SceneOptMovComm(void); /* DWCi_SceneOptMovComm */
void DWCi_SceneOptMovComplete(void); /* DWCi_SceneOptMovComplete */
void DWCi_SceneOptMovConfirm(void); /* DWCi_SceneOptMovConfirm */
void DWCi_SceneOptMovConfirm1(void); /* DWCi_SceneOptMovConfirm1 */
void DWCi_SceneOptMovDisconnect(void); /* DWCi_SceneOptMovDisconnect */
void DWCi_SceneOptMovFailure(void); /* DWCi_SceneOptMovFailure */
void DWCi_SceneOptMovUser(void); /* DWCi_SceneOptMovUser */
void DWCi_SceneOptMovWait(void); /* DWCi_SceneOptMovWait */
void DWCi_SceneSetAossButton(void); /* DWCi_SceneSetAossButton */
void DWCi_SceneSetAossComplete(void); /* DWCi_SceneSetAossComplete */
void DWCi_SceneSetApList(void); /* DWCi_SceneSetApList */
void DWCi_SceneSetEdit32(void); /* DWCi_SceneSetEdit32 */
void DWCi_SceneSetSearch(void); /* DWCi_SceneSetSearch */
void DWCi_SceneSetSelectWay(void); /* DWCi_SceneSetSelectWay */
void DWCi_SceneSetTestConfirm(void); /* DWCi_SceneSetTestConfirm */

/* screen.c */
void DWCi_SCREENlRenew(void); /* DWCi_SCREENlRenew */
void DWCi_SCREENlEnd(void); /* DWCi_SCREENlEnd */
void DWCi_SCREENlInit(const void *screen); /* DWCi_SCREENlInit: copies 0x600 bytes */

/* scrollbar.c: what 02243A94 tells */
enum {
    OV03_SCROLL_NONE,
    OV03_SCROLL_GRAB, /* the handle was touched */
    OV03_SCROLL_DRAG, /* and moved */
    OV03_SCROLL_RELEASE, /* and let go, or it jumped */
    OV03_SCROLL_UP, /* the arrow above the bar was touched */
    OV03_SCROLL_UP_END, /* and let go */
    OV03_SCROLL_DOWN, /* the arrow below the bar was touched */
    OV03_SCROLL_DOWN_END /* and let go */
};

void DWCi_SBlDisable(void); /* DWCi_SBlDisable */
void DWCi_SBlEnable(void); /* DWCi_SBlEnable */
void DWCi_SBlSet(s32 position); /* DWCi_SBlSet */
u8 DWCi_SBlGetState(void); /* DWCi_SBlGetState */
u8 DWCi_SBlGet(void); /* DWCi_SBlGet: the position */
void DWCi_SBlEnd(void); /* DWCi_SBlEnd */
void DWCi_SBlInit(s32 kind, s32 range, u16 x, u16 y, s32 position); /* DWCi_SBlInit */

/* search.c: an access point that the scan found */
enum { OV03_AP_OPEN, OV03_AP_WEP, OV03_AP_WPA /* the utility cannot set this one */ };

typedef struct {
    u8 ssid[0x20];
    u8 bssid[6]; /* 0x20 */
    u16 linkLevel; /* 0x26 */
    u8 security; /* 0x28 */
} Ov03ApEntry;

s32 DWCi_SEARCHlGetApInfo(Ov03ApEntry **entries); /* DWCi_SEARCHlGetApInfo: their number */
void DWCi_SEARCHlEnd(void); /* DWCi_SEARCHlEnd */

/* setting.c */
void DWCi_SETTINGlSetSetting(s32 index); /* DWCi_SETTINGlSetSetting */
void DWCi_SETTINGlSetSsid(const u8 *ssid); /* DWCi_SETTINGlSetSsid */

/* font.c */
void DWCi_FNTlClear(Ov03Text *text, s32 cl); /* DWCi_FNTlClear */
void DWCi_FNTlDrawStringEx(Ov03Text *text, s32 x, s32 y, s32 cl, s32 width, const u16 *str, s32 font); /* DWCi_FNTlDrawStringEx */
void DWCi_FNTlDeleteBg(Ov03Text *text); /* DWCi_FNTlDeleteBg */

/* str.c */
s32 DWCi_STRlNLen(const u8 *s, s32 n); /* DWCi_STRlNLen */

/* The SDK's PAD_DetectFold (nitro/pad.h), under a name of ours: the button word that the arm7 writes, bit 15 = closed */
static inline BOOL Ov03DetectFold(void)
{
    return (*(u16 *)0x027FFFA8 & 0x8000) >> 15;
}

#endif
