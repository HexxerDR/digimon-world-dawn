#ifndef OV03_W5LO3_H
#define OV03_W5LO3_H
/* Wi-Fi setup screen (ov03, Nintendo's DWC utility): what sceneoptmovcomm.c to scenesetaplist.c (0x022365E0 to 0x0223A204) need
   beyond ov03_util.h (w5lo3). OUR OWN header, not copied: from our matched definitions and the ROM. Names in the
   comments as in pokebw2, lib/dwcutilui (a newer version). */
#include "types.h"
#include "ov03_util.h"

/* anime.c */
void func_ov03_0222F198(void); /* DWCi_ANIMElEnd */
void func_ov03_0222F1D8(s32 variant); /* DWCi_ANIMElInitEx */

/* sound.c */
void func_ov03_02244D2C(void); /* DWCi_SNDlStop */

/* the scenes: each is handed to 02233B00 */
void func_ov03_02236880(void); /* DWCi_SceneOptMovComm */
void func_ov03_02236B28(void); /* DWCi_SceneOptMovComplete */
void func_ov03_02236DD8(void); /* DWCi_SceneOptMovConfirm */
void func_ov03_02237194(void); /* DWCi_SceneOptMovConfirm1 */
void func_ov03_022373F8(void); /* DWCi_SceneOptMovDisconnect */
void func_ov03_022377F4(void); /* DWCi_SceneOptMovFailure */
void func_ov03_02237BE8(void); /* DWCi_SceneOptMovUser */
void func_ov03_022380E8(void); /* DWCi_SceneOptMovWait */
void func_ov03_0223877C(void); /* DWCi_SceneSetAossButton */
void func_ov03_02238A14(void); /* DWCi_SceneSetAossComplete */
void func_ov03_0223A11C(void); /* DWCi_SceneSetApList */
void func_ov03_0223ACD4(void); /* DWCi_SceneSetEdit32 */
void func_ov03_022403E4(void); /* DWCi_SceneSetSearch */
void func_ov03_02241A08(void); /* DWCi_SceneSetSelectWay */
void func_ov03_022424C0(void); /* DWCi_SceneSetTestConfirm */

/* screen.c */
void func_ov03_02243414(void); /* DWCi_SCREENlRenew */
void func_ov03_0224342C(void); /* DWCi_SCREENlEnd */
void func_ov03_0224345C(const void *screen); /* DWCi_SCREENlInit: copies 0x600 bytes */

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

void func_ov03_02243A58(void); /* DWCi_SBlDisable */
void func_ov03_02243A70(void); /* DWCi_SBlEnable */
void func_ov03_02243A88(s32 position); /* DWCi_SBlSet */
u8 func_ov03_02243A94(void); /* DWCi_SBlGetState */
u8 func_ov03_02243AA8(void); /* DWCi_SBlGet: the position */
void func_ov03_02243ABC(void); /* DWCi_SBlEnd */
void func_ov03_02243AFC(s32 kind, s32 range, u16 x, u16 y, s32 position); /* DWCi_SBlInit */

/* search.c: an access point that the scan found */
enum { OV03_AP_OPEN, OV03_AP_WEP, OV03_AP_WPA /* the utility cannot set this one */ };

typedef struct {
    u8 ssid[0x20];
    u8 bssid[6]; /* 0x20 */
    u16 linkLevel; /* 0x26 */
    u8 security; /* 0x28 */
} Ov03ApEntry;

s32 func_ov03_02243E80(Ov03ApEntry **entries); /* DWCi_SEARCHlGetApInfo: their number */
void func_ov03_022440B4(void); /* DWCi_SEARCHlEnd */

/* setting.c */
void func_ov03_02244768(s32 index); /* DWCi_SETTINGlSetSetting */
void func_ov03_02244C48(const u8 *ssid); /* DWCi_SETTINGlSetSsid */

/* font.c */
void func_ov03_0224B01C(Ov03Text *text, s32 cl); /* DWCi_FNTlClear */
void func_ov03_0224B06C(Ov03Text *text, s32 x, s32 y, s32 cl, s32 width, const u16 *str, s32 font); /* DWCi_FNTlDrawStringEx */
void func_ov03_0224B1CC(Ov03Text *text); /* DWCi_FNTlDeleteBg */

/* str.c */
s32 func_ov03_0224C8E8(const u8 *s, s32 n); /* DWCi_STRlNLen */

/* The SDK's PAD_DetectFold (nitro/pad.h), under a name of ours: the button word that the arm7 writes, bit 15 = closed */
static inline BOOL Ov03DetectFold(void)
{
    return (*(u16 *)0x027FFFA8 & 0x8000) >> 15;
}

#endif
