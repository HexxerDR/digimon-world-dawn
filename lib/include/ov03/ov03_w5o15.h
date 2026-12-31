#ifndef OV03_W5O15_H
#define OV03_W5O15_H
/* Wi-Fi setup screen (ov03, Nintendo's DWC utility): what sceneoptmenu.c, scenesetedit32.c to scenesetlistsave.c,
   scenesetselectap.c, scenesetselectway.c and scrollbar.c to step.c need beyond ov03_util.h. OUR OWN header, not
   copied: from our matched definitions and the ROM. Names in the comments as in pokebw2, lib/dwcutilui (a newer version). Lines that
   ov03_w5lo3.h has too are the same there. */
#include "types.h"
#include "nitro_hwreg.h"
#include "ov03_util.h"

/* the scenes: each is handed to 02233B00 */
void func_ov03_02237194(void); /* DWCi_SceneOptMovConfirm1 */
void func_ov03_0223877C(void); /* DWCi_SceneSetAossButton */
void func_ov03_0223A11C(void); /* DWCi_SceneSetApList */
void func_ov03_0223ACD4(void); /* DWCi_SceneSetEdit32 */
void func_ov03_0223BA8C(void); /* DWCi_SceneSetEditAddress */
void func_ov03_0223E890(void); /* DWCUtilAddressSettings_Init: the list of a connection's settings */
void func_ov03_0223ECF4(void); /* DWCi_SceneSetListSave */
void func_ov03_0223FE3C(void); /* DWCi_SceneSetRakuReady */
void func_ov03_022403E4(void); /* DWCi_SceneSetSearch */
void func_ov03_02241A08(void); /* DWCi_SceneSetSelectWay */
void func_ov03_02241F0C(void); /* DWCi_SceneSetTest */
void func_ov03_022424C0(void); /* DWCi_SceneSetTestConfirm */
void func_ov03_02242B60(void); /* DWCi_SceneSetUsbReady */

/* scenesetlist.c */
void func_ov03_0223C338(s32 from); /* DWCi_SetListReturn: 0 = from the choice of the connection, 1 = from that of the way */

/* a place on the screen */
typedef struct {
    u16 x;
    u16 y;
    u16 width;
    u16 height;
} Ov03TextBox;

/* input.c */
BOOL func_ov03_0224BCD8(const Ov03TextBox *box); /* DWCi_TPlCheckATrigger */

/* The SDK's G2S_SetBG0Priority to G2_SetBG3Priority (nitro/gx/gx_bgcnt.h), under names of ours */
static inline void Ov03SetSubBg0Priority(int priority)
{
    reg_G2S_DB_BG0CNT = (u16)((reg_G2S_DB_BG0CNT & ~3) | (priority << 0));
}

static inline void Ov03SetSubBg1Priority(int priority)
{
    reg_G2S_DB_BG1CNT = (u16)((reg_G2S_DB_BG1CNT & ~3) | (priority << 0));
}

static inline void Ov03SetBg0Priority(int priority)
{
    reg_G2_BG0CNT = (u16)((reg_G2_BG0CNT & ~3) | (priority << 0));
}

static inline void Ov03SetBg1Priority(int priority)
{
    reg_G2_BG1CNT = (u16)((reg_G2_BG1CNT & ~3) | (priority << 0));
}

static inline void Ov03SetBg2Priority(int priority)
{
    reg_G2_BG2CNT = (u16)((reg_G2_BG2CNT & ~3) | (priority << 0));
}

static inline void Ov03SetBg3Priority(int priority)
{
    reg_G2_BG3CNT = (u16)((reg_G2_BG3CNT & ~3) | (priority << 0));
}

/* The SDK's G2_SetBG0Offset and G2_SetBG2Offset (nitro/gx/g2.h), under names of ours */
static inline void Ov03SetBg0Offset(s32 x, s32 y)
{
    reg_G2_BG0OFS = (x & 0x1ff) | ((y << 16) & 0x1ff0000);
}

static inline void Ov03SetBg2Offset(s32 x, s32 y)
{
    reg_G2_BG2OFS = (x & 0x1ff) | ((y << 16) & 0x1ff0000);
}

/* font.c */
void func_ov03_0224B01C(Ov03Text *text, s32 cl); /* DWCi_FNTlClear */
void func_ov03_0224B06C(Ov03Text *text, s32 x, s32 y, s32 cl, s32 width, const u16 *str, s32 font); /* DWCi_FNTlDrawStringEx */

/* str.c */
s32 func_ov03_0224C8E8(const u8 *s, s32 n); /* DWCi_STRlNLen */

/* screen.c */
void func_ov03_022432C4(const void *palette); /* DWCi_SCREENlSetPalette */
void func_ov03_022433BC(const u16 *src, s32 offset, s32 width, s32 rows); /* DWCi_SCREENlCopy */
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
void func_ov03_02243AFC(s32 kind, s32 range, u16 x, u16 y, s32 position); /* DWCi_SBlInit; x, y u16 as in 0224B704, which gets them */

/* foundation.c and input.c */
void func_ov03_0224B704(u16 x, u16 y, Ov03Point *point); /* DWCi_InputCoord */
BOOL func_ov03_0224BC90(Ov03Point *point); /* DWCi_TPlGet: FALSE = no touch, point is that of the frame before */
BOOL func_ov03_0224BD8C(const Ov03Rect *rect); /* DWCi_TPlCheckRepeat */

/* sound.c */
void func_ov03_02244D2C(void); /* DWCi_SNDlStop */
void func_ov03_02244D4C(s32 tracks, s32 pitch); /* DWCi_SNDlSetPitch */
void func_ov03_02244D70(s32 volume); /* DWCi_SNDlSetVolume */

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

/* setting.c: a connection as the console keeps it (the SDK's DWCBMApInfo) */
enum { OV03_SETUP_BY_HAND, OV03_SETUP_AOSS, OV03_SETUP_RAKU, OV03_SETUP_NONE = 0xff };
enum { OV03_WEP_NONE, OV03_WEP_40, OV03_WEP_104, OV03_WEP_128 };

typedef struct {
    u8 ispId[0x20];
    u8 ispPass[0x20];
    u8 ssid[0x20]; /* 0x40 */
    u8 aossSsid[0x20]; /* 0x60 */
    u8 wepKey[4][0x10]; /* 0x80 */
    u8 ip[4]; /* 0xc0: 0 = DHCP */
    u8 gateway[4]; /* 0xc4 */
    u8 dns[2][4]; /* 0xc8: 0 = DHCP */
    u8 netmask; /* 0xd0: how many bits */
    u8 wep2[4][5]; /* 0xd1 */
    u8 authType; /* 0xe5 */
    u8 wepMode : 2; /* 0xe6 */
    u8 wepNotation : 6; /* 1 = the key was entered as text */
    u8 setType; /* 0xe7 */
    u8 unkE8[7];
    u8 state; /* 0xef: in the first two of them, the connections in use */
} Ov03Connection;

/* the bytes of Ov03SettingsEdit.connection (ov03_util.h, which is frozen now: the field should get this type) */
#define OV03_CONNECTION(edit) ((Ov03Connection *)(edit)->connection)

/* setting.c; digits: four numbers of three digits each, filled up with blanks on the left */
void func_ov03_0224414C(const u8 *digits, u8 *address); /* DWCi_SETTINGlConvAddress */
void func_ov03_022443FC(s32 index); /* DWCi_SETTINGlErasePage */
void func_ov03_02244680(void); /* DWCi_SETTINGlSet: saves the connection being edited */
void func_ov03_02244768(s32 index); /* DWCi_SETTINGlSetSetting */
u8 func_ov03_02244850(s32 index); /* DWCi_SETTINGlGetSetType */
void func_ov03_02244868(u8 *digits); /* DWCi_SETTINGlGetDnsS */
void func_ov03_022448B4(u8 *digits); /* DWCi_SETTINGlGetDnsP */
void func_ov03_02244900(u8 *digits); /* DWCi_SETTINGlGetGateway */
void func_ov03_0224494C(u8 *digits); /* DWCi_SETTINGlGetNetMask */
void func_ov03_02244990(u8 *digits); /* DWCi_SETTINGlGetIp */
void func_ov03_022449D4(u8 *ssid); /* DWCi_SETTINGlGetSsid */
void func_ov03_022449F8(const u8 *digits); /* DWCi_SETTINGlSetDnsS */
void func_ov03_02244A1C(const u8 *digits); /* DWCi_SETTINGlSetDnsP */
void func_ov03_02244A40(const u8 *digits); /* DWCi_SETTINGlSetGateway */
void func_ov03_02244A64(const u8 *digits); /* DWCi_SETTINGlSetNetMask */
void func_ov03_02244A80(const u8 *digits); /* DWCi_SETTINGlSetIp */
void func_ov03_02244A9C(const u8 *key); /* DWCi_SETTINGlSetWep */
void func_ov03_02244C48(const u8 *ssid); /* DWCi_SETTINGlSetSsid */
void func_ov03_02244C80(BOOL autoDns); /* DWCi_SETTINGlSetDnsAuto */
void func_ov03_02244C94(BOOL autoAddress); /* DWCi_SETTINGlSetIpAuto */

/* step.c */
BOOL func_ov03_02244F18(void); /* DWCi_STEPlIsEnd */
BOOL func_ov03_02245344(void); /* DWCi_STEPlGet: TRUE = still moving in */
void func_ov03_0224544C(void); /* DWCi_STEPlEnd */

/* Library functions in arm9 */
typedef struct {
    unsigned long long userId; /* 0 = none yet */
    u8 unk08[12];
} Ov03WiFiInfo; /* DWCWiFiInfo */

u16 sub_020192e8(const u16 *table, const void *data, u32 size); /* MATH_CalcCRC16 */
void sub_02019420(u16 *table, u32 poly); /* MATHi_CRC16InitTableRev */
s32 sub_0201fb80(const u8 *s); /* atol */
s32 sub_02021b24(u16 *dest, u32 size, const u16 *format, ...); /* swprintf */
const u8 *sub_020a8dd8(const Ov03WiFiInfo *info); /* DWCi_BACKUPlConvWifiInfo: the info packed into 14 bytes */
BOOL sub_020a9588(const u8 *address); /* DWC_BACKUPlCheckAddress */
BOOL sub_020a95b4(const u8 *address, const u8 *mask); /* DWC_BACKUPlCheckIp */
void sub_020a9658(s32 bits, u8 *mask); /* DWCi_BACKUPlConvMaskAddr */
u8 sub_020a9688(const u8 *mask); /* DWCi_BACKUPlConvMaskCidr */
void sub_020a9784(void *pages, const BOOL *write, void *work); /* writes the pages marked of the console's Wi-Fi settings */
BOOL sub_020a9810(void *pages); /* and reads them */
void sub_020a9970(Ov03WiFiInfo *info); /* DWC_BM_GetWiFiInfo */
void sub_020aa24c(Ov03WiFiInfo *info); /* DWCi_AUTH_GetNewWiFiInfo */
void sub_020c334c(void *handle, s32 tracks, s32 pitch); /* NNS_SndPlayerSetTrackPitch */
void sub_020c33bc(void *handle, s32 volume); /* NNS_SndPlayerSetVolume */
void sub_020c4018(void *archive, void *data); /* NNS_SndArcInitOnMemory */

#endif
