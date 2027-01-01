/* sceneOptInfo.c (ov03, 0x022358CC): the console's MAC address and Wi-Fi ID on the Wi-Fi setup screen (sceneoptinfo.c of Nintendo's DWC utility).
 * Our own C. Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"

typedef struct {
    u16 x;
    u16 y;
    u16 width;
    u16 height;
} Ov03TextBox;

typedef struct {
    unsigned long long userId; /* 0 = none yet */
    u8 notAttestedIdAndPass[12];
} Ov03WiFiInfo; /* DWCWiFiInfo */

/* Library functions in arm9 */
s32 swprintf(u16 *dest, u32 size, const u16 *format, ...); /* swprintf */
void DWCi_BM_GetWiFiInfo(Ov03WiFiInfo *info); /* DWC_BM_GetWiFiInfo */

/* 0x0224FC5C */
const Ov03TextBox A_MAC = { 8, 64, 240, 28 }; /* the MAC address */
/* 0x0224FC64 */
const Ov03TextBox A_ID = { 8, 120, 240, 28 }; /* the Wi-Fi ID */

void sceneoptinfo_endScene2(void);
void sceneoptinfo_endScene1(void);
void sceneoptinfo_endScene(void);
void sceneoptinfo_button(void);
void sceneoptinfo_draw(void);
void sceneoptinfo_input(void);
void sceneoptinfo_procScene(void);
void sceneoptinfo_procInit2(void);
void sceneoptinfo_procInit1(void);
void sceneoptinfo_procInit(void);
void drawInfo(void);
void sceneoptinfo_initGraphics(void);

/* 0x02235DB0 DWCi_SceneOptInfo */
void DWCi_SceneOptInfo(void)
{
    sceneoptinfo_initGraphics();
    DWCi_HLlLoad(0x11);
    DWCi_COMMENTlDispEx(0x3a, -1, 0);
    drawInfo();
    DWCi_ChangeScene(sceneoptinfo_procInit);
}

/* 0x02235D14 initGraphics */
void sceneoptinfo_initGraphics(void)
{
    DWCi_CMNlLoadResource("char/jb5Info.nsc.l", GX_LoadBG2Scr);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x02235B30 drawInfo: writes both: the ID in four groups of four digits, the last one its last digit and three zeros */
void drawInfo(void)
{
    unsigned long long id;
    s32 i;
    Ov03WiFiInfo info;
    s32 groups[4];
    u8 mac[6];
    u16 line[20];
    Ov03Text *text;

    text = DWCi_FNTlFormBgEx(0, 0);
    OS_GetMacAddress(mac);
    swprintf(line, 20, L"%02X-%02X-%02X-%02X-%02X-%02X", mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
    DWCi_FNTlDrawRect(text, A_MAC.x, A_MAC.y, A_MAC.width, A_MAC.height, 2, 0x480, line);
    DWCi_BM_GetWiFiInfo(&info);
    id = info.userId;
    if (id != 0) {
        groups[3] = (id % 10) * 1000;
        id /= 10;
        for (i = 0; i < 3; i++) {
            groups[2 - i] = id % 10000;
            id /= 10000;
        }
        swprintf(line, 20, L"%04d-%04d-%04d-%04d", groups[0], groups[1], groups[2], groups[3]);
    } else {
        swprintf(line, 20, L"-------------------");
    }
    DWCi_FNTlDrawRect(text, A_ID.x, A_ID.y, A_ID.width, A_ID.height, 2, 0x480, line);
    DWCi_FNTlRenewBg(text);
}

/* 0x02235AD4 procInit */
void sceneoptinfo_procInit(void)
{
    DWCi_EFFlFade(2, 1, 1, 8);
    DWCi_EFFlFade(2, 0, 0x15, 8);
    DWCi_GXlVisible(1, 1);
    DWCi_GXlVisible(0, 0x15);
    DWCi_ChangeScene(sceneoptinfo_procInit1);
}

/* 0x02235A88 procInit1 */
void sceneoptinfo_procInit1(void)
{
    if (DWCi_EFFlCheck(1) == 0 && DWCi_EFFlCheck(0) == 0) {
        DWCi_CMNlButton(2);
        DWCi_ChangeScene(sceneoptinfo_procInit2);
    }
}

/* 0x02235A54 procInit2 */
void sceneoptinfo_procInit2(void)
{
    if (DWCi_BTNlGet() != -2) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(sceneoptinfo_procScene);
    }
}

/* 0x02235A38 procScene */
void sceneoptinfo_procScene(void)
{
    sceneoptinfo_input();
    sceneoptinfo_draw();
    sceneoptinfo_button();
}

/* 0x02235A0C input */
void sceneoptinfo_input(void)
{
    if (DWCi_IPTlCheckTrigger(2)) {
        DWCi_BTNlSet(0);
    }
}

/* 0x02235A08 draw */
void sceneoptinfo_draw(void)
{
}

/* 0x022359D4 button */
void sceneoptinfo_button(void)
{
    if (DWCi_BTNlGet() == 0) {
        DWCi_SNDlPlay(7);
        DWCi_ChangeScene(sceneoptinfo_endScene);
    }
}

/* 0x022359AC endScene */
void sceneoptinfo_endScene(void)
{
    DWCi_BTNlDisable();
    DWCi_EFFlWait(8);
    DWCi_ChangeScene(sceneoptinfo_endScene1);
}

/* 0x02235950 endScene1 */
void sceneoptinfo_endScene1(void)
{
    if (DWCi_EFFlCheck(1) == 0) {
        DWCi_BTNlEnd();
        DWCi_EFFlFade(3, 1, 1, 8);
        DWCi_EFFlFade(3, 0, 0x15, 8);
        DWCi_ChangeScene(sceneoptinfo_endScene2);
    }
}

/* 0x022358CC endScene2 */
void sceneoptinfo_endScene2(void)
{
    if (DWCi_EFFlCheck(1) == 0 && DWCi_EFFlCheck(0) == 0 && DWCi_BTNlIsEnd()) {
        DWCi_FNTlDeleteBgLcd(0);
        DWCi_COMMENTlDelete();
        DWCi_GXlInvisible(1, 1);
        DWCi_GXlInvisible(0, 0x15);
        DWCi_SetParam_(0, 1);
        DWCi_ChangeScene(DWCi_SceneOptMenu);
    }
}
