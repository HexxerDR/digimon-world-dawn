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
void DWCi_SceneOptMovConfirm1(void); /* DWCi_SceneOptMovConfirm1 */
void DWCi_SceneSetAossButton(void); /* DWCi_SceneSetAossButton */
void DWCi_SceneSetApList(void); /* DWCi_SceneSetApList */
void DWCi_SceneSetEdit32(void); /* DWCi_SceneSetEdit32 */
void DWCi_SceneSetEditAddress(void); /* DWCi_SceneSetEditAddress */
void DWCi_SceneSetList(void); /* DWCUtilAddressSettings_Init: the list of a connection's settings */
void DWCi_SceneSetListSave(void); /* DWCi_SceneSetListSave */
void DWCi_SceneSetRakuReady(void); /* DWCi_SceneSetRakuReady */
void DWCi_SceneSetSearch(void); /* DWCi_SceneSetSearch */
void DWCi_SceneSetSelectWay(void); /* DWCi_SceneSetSelectWay */
void DWCi_SceneSetTest(void); /* DWCi_SceneSetTest */
void DWCi_SceneSetTestConfirm(void); /* DWCi_SceneSetTestConfirm */
void DWCi_SceneSetUsbReady(void); /* DWCi_SceneSetUsbReady */

/* scenesetlist.c */
void DWCi_SetListReturn(s32 from); /* DWCi_SetListReturn: 0 = from the choice of the connection, 1 = from that of the way */

/* a place on the screen */
typedef struct {
    u16 x;
    u16 y;
    u16 width;
    u16 height;
} Ov03TextBox;

/* input.c */
BOOL DWCi_TPlCheckATrigger(const Ov03TextBox *box); /* DWCi_TPlCheckATrigger */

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
void DWCi_FNTlClear(Ov03Text *text, s32 cl); /* DWCi_FNTlClear */
void DWCi_FNTlDrawStringEx(Ov03Text *text, s32 x, s32 y, s32 cl, s32 width, const u16 *str, s32 font); /* DWCi_FNTlDrawStringEx */

/* str.c */
s32 DWCi_STRlNLen(const u8 *s, s32 n); /* DWCi_STRlNLen */

/* screen.c */
void DWCi_SCREENlSetPalette(const void *palette); /* DWCi_SCREENlSetPalette */
void DWCi_SCREENlCopy(const u16 *src, s32 offset, s32 width, s32 rows); /* DWCi_SCREENlCopy */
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
void DWCi_SBlInit(s32 kind, s32 range, u16 x, u16 y, s32 position); /* DWCi_SBlInit; x, y u16 as in 0224B704, which gets them */

/* foundation.c and input.c */
void DWCi_InputCoord(u16 x, u16 y, Ov03Point *point); /* DWCi_InputCoord */
BOOL DWCi_TPlGet(Ov03Point *point); /* DWCi_TPlGet: FALSE = no touch, point is that of the frame before */
BOOL DWCi_TPlCheckRepeat(const Ov03Rect *rect); /* DWCi_TPlCheckRepeat */

/* sound.c */
void DWCi_SNDlStop(void); /* DWCi_SNDlStop */
void DWCi_SNDlSetPitch(s32 tracks, s32 pitch); /* DWCi_SNDlSetPitch */
void DWCi_SNDlSetVolume(s32 volume); /* DWCi_SNDlSetVolume */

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
    u8 rsv[7];
    u8 state; /* 0xef: in the first two of them, the connections in use */
} Ov03Connection;

/* the bytes of Ov03SettingsEdit.connection (ov03_util.h, which is frozen now: the field should get this type) */
#define OV03_CONNECTION(edit) ((Ov03Connection *)(edit)->connection)

/* setting.c; digits: four numbers of three digits each, filled up with blanks on the left */
void DWCi_SETTINGlConvAddress(const u8 *digits, u8 *address); /* DWCi_SETTINGlConvAddress */
void DWCi_SETTINGlErasePage(s32 index); /* DWCi_SETTINGlErasePage */
void DWCi_SETTINGlSet(void); /* DWCi_SETTINGlSet: saves the connection being edited */
void DWCi_SETTINGlSetSetting(s32 index); /* DWCi_SETTINGlSetSetting */
u8 DWCi_SETTINGlGetSetType(s32 index); /* DWCi_SETTINGlGetSetType */
void DWCi_SETTINGlGetDnsS(u8 *digits); /* DWCi_SETTINGlGetDnsS */
void DWCi_SETTINGlGetDnsP(u8 *digits); /* DWCi_SETTINGlGetDnsP */
void DWCi_SETTINGlGetGateway(u8 *digits); /* DWCi_SETTINGlGetGateway */
void DWCi_SETTINGlGetNetMask(u8 *digits); /* DWCi_SETTINGlGetNetMask */
void DWCi_SETTINGlGetIp(u8 *digits); /* DWCi_SETTINGlGetIp */
void DWCi_SETTINGlGetSsid(u8 *ssid); /* DWCi_SETTINGlGetSsid */
void DWCi_SETTINGlSetDnsS(const u8 *digits); /* DWCi_SETTINGlSetDnsS */
void DWCi_SETTINGlSetDnsP(const u8 *digits); /* DWCi_SETTINGlSetDnsP */
void DWCi_SETTINGlSetGateway(const u8 *digits); /* DWCi_SETTINGlSetGateway */
void DWCi_SETTINGlSetNetMask(const u8 *digits); /* DWCi_SETTINGlSetNetMask */
void DWCi_SETTINGlSetIp(const u8 *digits); /* DWCi_SETTINGlSetIp */
void DWCi_SETTINGlSetWep(const u8 *key); /* DWCi_SETTINGlSetWep */
void DWCi_SETTINGlSetSsid(const u8 *ssid); /* DWCi_SETTINGlSetSsid */
void DWCi_SETTINGlSetDnsAuto(BOOL autoDns); /* DWCi_SETTINGlSetDnsAuto */
void DWCi_SETTINGlSetIpAuto(BOOL autoAddress); /* DWCi_SETTINGlSetIpAuto */

/* step.c */
BOOL DWCi_STEPlIsEnd(void); /* DWCi_STEPlIsEnd */
BOOL DWCi_STEPlGet(void); /* DWCi_STEPlGet: TRUE = still moving in */
void DWCi_STEPlEnd(void); /* DWCi_STEPlEnd */

/* Library functions in arm9 */
typedef struct {
    unsigned long long userId; /* 0 = none yet */
    u8 notAttestedIdAndPass[12];
} Ov03WiFiInfo; /* DWCWiFiInfo */

u16 MATH_CalcCRC16(const u16 *table, const void *data, u32 size); /* MATH_CalcCRC16 */
void MATHi_CRC16InitTableRev(u16 *table, u32 poly); /* MATHi_CRC16InitTableRev */
s32 atol(const u8 *s); /* atol */
s32 swprintf(u16 *dest, u32 size, const u16 *format, ...); /* swprintf */
const u8 *DWCi_BACKUPlConvWifiInfo(const Ov03WiFiInfo *info); /* DWCi_BACKUPlConvWifiInfo: the info packed into 14 bytes */
BOOL DWC_BACKUPlCheckAddress(const u8 *address); /* DWC_BACKUPlCheckAddress */
BOOL DWC_BACKUPlCheckIp(const u8 *address, const u8 *mask); /* DWC_BACKUPlCheckIp */
void DWCi_BACKUPlConvMaskAddr(s32 bits, u8 *mask); /* DWCi_BACKUPlConvMaskAddr */
u8 DWCi_BACKUPlConvMaskCidr(const u8 *mask); /* DWCi_BACKUPlConvMaskCidr */
void DWCi_BACKUPlWritePage(void *pages, const BOOL *write, void *work); /* writes the pages marked of the console's Wi-Fi settings */
BOOL DWCi_BACKUPlRead(void *pages); /* and reads them */
void DWCi_BM_GetWiFiInfo(Ov03WiFiInfo *info); /* DWC_BM_GetWiFiInfo */
void DWCi_AUTH_GetNewWiFiInfo(Ov03WiFiInfo *info); /* DWCi_AUTH_GetNewWiFiInfo */
void NNS_SndPlayerSetTrackPitch(void *handle, s32 tracks, s32 pitch); /* NNS_SndPlayerSetTrackPitch */
void NNS_SndPlayerSetVolume(void *handle, s32 volume); /* NNS_SndPlayerSetVolume */
void NNS_SndArcInitOnMemory(void *archive, void *data); /* NNS_SndArcInitOnMemory */

#endif
