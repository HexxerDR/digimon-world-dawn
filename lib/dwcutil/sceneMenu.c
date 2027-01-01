/* sceneMenu.c (ov03, 0x02234B40): the main menu of the Wi-Fi setup screen (scenemenu.c of Nintendo's DWC utility): connection settings or options.
 * Our own C, but for one function:
 * Public code: pokebw2, lib/dwcutilui/src/scenemenu.c for 0x02234DBC, with our names.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"

/* the places of the two buttons and of the cursor (the public version has the cursor's first; the ROM has the buttons' first) */
/* 0x0224FC24 */
const Ov03Rect scenemenu_R_TOUCH[2] = { { 8, 32, 172, 160 }, { 180, 32, 248, 160 } };
/* 0x0224FC34 */
const Ov03Rect scenemenu_R_FOCUS[2] = { { 6, 30, 158, 146 }, { 178, 30, 234, 146 } };
/* 0x02253A80 */
u8 scenemenu_FocusPos; /* the chosen button */
/* 0x02253A84 */
void *scenemenu_Palette; /* the palette that lights up a button */

void scenemenu_dispPushButton(void);
void scenemenu_moveFocus(s32 direction);
void scenemenu_endScene2(void);
void scenemenu_endScene1(void);
void scenemenu_endScene(void);
void scenemenu_button(void);
void scenemenu_draw(void);
void scenemenu_input(void);
void scenemenu_procScene(void);
void scenemenu_procInit2(void);
void scenemenu_procInit1(void);
void scenemenu_procInit(void);
void scenemenu_initGraphics(void);

/* 0x022350F8 DWCi_SceneMenu */
void DWCi_SceneMenu(void)
{
    scenemenu_initGraphics();
    DWCi_HLlLoad(0);
    DWCi_COMMENTlDispEx(0x2e, -1, 0);
    DWCi_STEPlChangeScr(4);
    DWCi_FOCUSlDisp4(scenemenu_R_FOCUS[scenemenu_FocusPos].left, scenemenu_R_FOCUS[scenemenu_FocusPos].right, scenemenu_R_FOCUS[scenemenu_FocusPos].top,
                       scenemenu_R_FOCUS[scenemenu_FocusPos].bottom);
    DWCi_ChangeScene(scenemenu_procInit);
}

/* 0x02235004 initGraphics */
void scenemenu_initGraphics(void)
{
    char palettePath[] = "char/ybBgStep11.ncl.l";

    DWCi_CMNlLoadResource("char/jbBgStep1.ncg.l", GX_LoadBG2Char);
    DWCi_CMNlLoadResource("char/jbBgStep1.ncl.l", GX_LoadBGPltt);
    DWCi_CMNlLoadResource("char/jb2Menu.nsc.l", GX_LoadBG2Scr);
    scenemenu_Palette = DWCi_ARClReadEx(DWCi_Char(palettePath), 0, 4);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x02234FA8 procInit */
void scenemenu_procInit(void)
{
    DWCi_EFFlFade(2, 1, 1, 8);
    DWCi_EFFlFade(2, 0, 0x14, 8);
    DWCi_GXlVisible(1, 1);
    DWCi_GXlVisible(0, 0x14);
    DWCi_ChangeScene(scenemenu_procInit1);
}

/* 0x02234F5C procInit1 */
void scenemenu_procInit1(void)
{
    if (DWCi_EFFlCheck(1) == 0 && DWCi_EFFlCheck(0) == 0) {
        DWCi_CMNlButton(0);
        DWCi_ChangeScene(scenemenu_procInit2);
    }
}

/* 0x02234F28 procInit2: waits for the buttons at the bottom */
void scenemenu_procInit2(void)
{
    if (DWCi_BTNlGet() != -2) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(scenemenu_procScene);
    }
}

/* 0x02234F0C procScene */
void scenemenu_procScene(void)
{
    scenemenu_input();
    scenemenu_draw();
    scenemenu_button();
}

/* 0x02234DBC input (public code) */
void scenemenu_input(void)
{
    u32 i;

    for (i = 0; i < 2; i++) {
        if (DWCi_TPlCheckTrigger(&scenemenu_R_TOUCH[i])) {
            DWCi_BTNlSet(1);
            scenemenu_FocusPos = i;
            DWCi_FOCUSlDisp4(scenemenu_R_FOCUS[scenemenu_FocusPos].left, scenemenu_R_FOCUS[scenemenu_FocusPos].right,
                               scenemenu_R_FOCUS[scenemenu_FocusPos].top, scenemenu_R_FOCUS[scenemenu_FocusPos].bottom);
            return;
        }
    }
    if (DWCi_IPTlCheckTrigger(1)) {
        DWCi_BTNlSet(1);
    } else if (DWCi_IPTlCheckTrigger(2)) {
        DWCi_BTNlSet(0);
    } else if (DWCi_IPTlCheckRepeat(0x40)) {
        scenemenu_moveFocus(1);
    } else if (DWCi_IPTlCheckRepeat(0x80)) {
        scenemenu_moveFocus(3);
    } else if (DWCi_IPTlCheckRepeat(0x20)) {
        scenemenu_moveFocus(0);
    } else if (DWCi_IPTlCheckRepeat(0x10)) {
        scenemenu_moveFocus(2);
    }
}

/* 0x02234DB8 draw */
void scenemenu_draw(void)
{
}

/* 0x02234D58 button: 0 = back, 1 = the chosen button */
void scenemenu_button(void)
{
    switch (DWCi_BTNlGet()) {
    case 0:
        DWCi_SNDlPlay(7);
        DWCi_ChangeScene(DWCi_SceneEnd);
        break;
    case 1:
        DWCi_SNDlPlay(6);
        scenemenu_dispPushButton();
        DWCi_ChangeScene(scenemenu_endScene);
        break;
    }
}

/* 0x02234D30 endScene */
void scenemenu_endScene(void)
{
    DWCi_BTNlDisable();
    DWCi_EFFlWait(8);
    DWCi_ChangeScene(scenemenu_endScene1);
}

/* 0x02234CD8 endScene1 */
void scenemenu_endScene1(void)
{
    if (DWCi_EFFlCheck(1) == 0) {
        DWCi_EFFlFade(3, 1, 1, 8);
        DWCi_EFFlFade(3, 0, 0x14, 8);
        DWCi_ChangeScene(scenemenu_endScene2);
    }
}

/* 0x02234C14 endScene2 */
void scenemenu_endScene2(void)
{
    if (DWCi_EFFlCheck(1) == 0 && DWCi_EFFlCheck(0) == 0) {
        DWCi_FOCUSlDelete();
        DWCi_COMMENTlDelete();
        DWCi_ARClRelease(scenemenu_Palette);
        DWCi_GXlInvisible(1, 1);
        DWCi_GXlInvisible(0, 0x14);
        switch (scenemenu_FocusPos) {
        case 0:
            DWCi_SetParam_(1, 0);
            DWCi_ChangeScene(DWCi_SceneSetSelectAp);
            break;
        case 1:
            DWCi_SetParam_(0, 0);
            DWCi_ChangeScene(DWCi_SceneOptMenu);
            break;
        }
    }
}

/* 0x02234B90 moveFocus: only left and right have an effect */
void scenemenu_moveFocus(s32 direction)
{
    if (direction != 1 && direction != 3) {
        scenemenu_FocusPos ^= 1;
        DWCi_SNDlPlay(8);
        DWCi_FOCUSlDisp4(scenemenu_R_FOCUS[scenemenu_FocusPos].left, scenemenu_R_FOCUS[scenemenu_FocusPos].right, scenemenu_R_FOCUS[scenemenu_FocusPos].top,
                           scenemenu_R_FOCUS[scenemenu_FocusPos].bottom);
    }
}

/* 0x02234B40 dispPushButton */
void scenemenu_dispPushButton(void)
{
    u8 rows[2] = { 1, 2 };

    DWCi_SCREENlCopyPalette(scenemenu_Palette, rows[scenemenu_FocusPos], rows[scenemenu_FocusPos]);
}
