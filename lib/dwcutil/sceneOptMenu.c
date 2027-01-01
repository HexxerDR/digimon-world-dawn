/* sceneOptMenu.c (ov03, 0x02235DEC): the options menu of the Wi-Fi setup screen (sceneoptmenu.c of Nintendo's DWC utility): the console's information,
 * erase the settings, move them. Our own C, but for one function:
 * Public code: pokebw2, lib/dwcutilui/src/sceneoptmenu.c for 0x02236148, with our names.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"
#include "ov03_w5o15.h"

/* 0x0224FC6C */
const u8 sceneoptmenu_PALETTE_NUM[3] = { 1, 2, 3 }; /* the rows of the palette that light up each button */
/* where the buttons are touched, and where the cursor goes */
/* 0x0224FCA4 */
const Ov03Rect sceneoptmenu_R_TOUCH[3] = { { 8, 36, 248, 68 }, { 8, 80, 248, 112 }, { 8, 124, 248, 156 } };
/* 0x0224FCBC */
const Ov03Rect sceneoptmenu_R_FOCUS[3] = { { 6, 34, 234, 54 }, { 6, 78, 234, 98 }, { 6, 122, 234, 142 } };
/* 0x0224FC70 */
const Ov03Point sceneoptmenu_C_ICON = { 224, 132 }; /* the sprite's position */

/* 0x02253A90 */
u8 sceneoptmenu_Choose; /* it was pressed */
/* 0x02253A8C */
u8 sceneoptmenu_FocusPos; /* the chosen button */
/* 0x02253A94 */
void *sceneoptmenu_Palette; /* the palette that lights up a button */
/* 0x02253A98 */
Ov03Oam *sceneoptmenu_Icon; /* the sprite */

void sceneoptmenu_dispPush(void);
void sceneoptmenu_moveFocus(s32 direction);
void sceneoptmenu_endScene2(void);
void sceneoptmenu_endScene1(void);
void sceneoptmenu_endScene(void);
void sceneoptmenu_button(void);
void sceneoptmenu_draw(void);
void sceneoptmenu_input(void);
void sceneoptmenu_procScene(void);
void sceneoptmenu_procInit2(void);
void sceneoptmenu_procInit1(void);
void sceneoptmenu_procInit(void);
void sceneoptmenu_initGraphics(void);

/* 0x022364EC DWCi_SceneOptMenu */
void DWCi_SceneOptMenu(void)
{
    sceneoptmenu_Choose = FALSE;
    sceneoptmenu_initGraphics();
    DWCi_HLlLoad(0x10);
    DWCi_STEPlChangeScr(3);
    DWCi_COMMENTlDispEx(0x39, -1, 0);
    sceneoptmenu_Icon = DWCi_CEINlSetExObj(0, 0x5b);
    Ov03SetObjPosition(sceneoptmenu_Icon, sceneoptmenu_C_ICON.x, sceneoptmenu_C_ICON.y);
    Ov03SetObjPriority(sceneoptmenu_Icon, 3);
    DWCi_FOCUSlDisp4(sceneoptmenu_R_FOCUS[sceneoptmenu_FocusPos].left, sceneoptmenu_R_FOCUS[sceneoptmenu_FocusPos].right, sceneoptmenu_R_FOCUS[sceneoptmenu_FocusPos].top,
                       sceneoptmenu_R_FOCUS[sceneoptmenu_FocusPos].bottom);
    DWCi_ChangeScene(sceneoptmenu_procInit);
}

/* 0x02236350 initGraphics: without a Wi-Fi ID the buttons for erasing and moving are grey */
void sceneoptmenu_initGraphics(void)
{
    char palettePath[] = "char/ybBgOption.ncl.l";
    char buttonPath[] = "char/ybBgOption1.ncl.l";
    Ov03WiFiInfo info;
    u8 *src;
    u8 *dst;
    s32 i;
    u8 *palette;

    DWCi_CMNlLoadResource("char/jbBgOption.ncg.l", GX_LoadBG2Char);
    DWCi_CMNlLoadResource("char/jb5OptMenu.nsc.l", GX_LoadBG2Scr);
    sceneoptmenu_Palette = DWCi_ARClReadEx(DWCi_Char(buttonPath), 0, 4);
    palette = DWCi_ARClReadEx(DWCi_Char(palettePath), 0, 4);
    DWCi_BM_GetWiFiInfo(&info);
    if (info.userId == 0) {
        src = palette + 0xc0;
        dst = palette + 0x40;
        for (i = 0; i < 2; i++) {
            MI_CpuCopy8(src, dst, 0x20);
            src += 0x20;
            dst += 0x20;
        }
    }
    DC_FlushRange(palette, 0x200);
    GX_LoadBGPltt(palette, 0, 0x200);
    DWCi_ARClRelease(palette);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x022362F4 procInit */
void sceneoptmenu_procInit(void)
{
    DWCi_EFFlFade(2, 1, 1, 8);
    DWCi_EFFlFade(2, 0, 0x14, 8);
    DWCi_GXlVisible(1, 1);
    DWCi_GXlVisible(0, 0x14);
    DWCi_ChangeScene(sceneoptmenu_procInit1);
}

/* 0x022362A8 procInit1 */
void sceneoptmenu_procInit1(void)
{
    if (DWCi_EFFlCheck(1) == 0 && DWCi_EFFlCheck(0) == 0) {
        DWCi_CMNlButton(0);
        DWCi_ChangeScene(sceneoptmenu_procInit2);
    }
}

/* 0x02236274 procInit2: waits for the buttons at the bottom */
void sceneoptmenu_procInit2(void)
{
    if (DWCi_BTNlGet() != -2) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(sceneoptmenu_procScene);
    }
}

/* 0x02236258 procScene */
void sceneoptmenu_procScene(void)
{
    sceneoptmenu_input();
    sceneoptmenu_draw();
    sceneoptmenu_button();
}

/* 0x02236148 input (public code) */
void sceneoptmenu_input(void)
{
    u32 i;

    for (i = 0; i < 3; i++) {
        if (DWCi_TPlCheckTrigger(&sceneoptmenu_R_TOUCH[i])) {
            DWCi_BTNlSet(1);
            sceneoptmenu_FocusPos = i;
            DWCi_FOCUSlDisp4(sceneoptmenu_R_FOCUS[sceneoptmenu_FocusPos].left, sceneoptmenu_R_FOCUS[sceneoptmenu_FocusPos].right,
                               sceneoptmenu_R_FOCUS[sceneoptmenu_FocusPos].top, sceneoptmenu_R_FOCUS[sceneoptmenu_FocusPos].bottom);
            return;
        }
    }
    if (DWCi_IPTlCheckTrigger(1)) {
        DWCi_BTNlSet(1);
    } else if (DWCi_IPTlCheckTrigger(2)) {
        DWCi_BTNlSet(0);
    } else if (DWCi_IPTlCheckRepeat(0x40)) {
        sceneoptmenu_moveFocus(1);
    } else if (DWCi_IPTlCheckRepeat(0x80)) {
        sceneoptmenu_moveFocus(3);
    }
}

/* 0x02236144 draw */
void sceneoptmenu_draw(void)
{
}

/* 0x02236098 button: 0 = back, 1 = the chosen button; without a Wi-Fi ID only the first one works */
void sceneoptmenu_button(void)
{
    Ov03WiFiInfo info;

    switch (DWCi_BTNlGet()) {
    case 0:
        DWCi_SNDlPlay(7);
        break;
    case 1:
        DWCi_BM_GetWiFiInfo(&info);
        if (sceneoptmenu_FocusPos != 0 && info.userId == 0) {
            DWCi_SNDlPlay(9);
            DWCi_BTNlSetForce(-1);
            return;
        }
        DWCi_SNDlPlay(6);
        sceneoptmenu_dispPush();
        sceneoptmenu_Choose = TRUE;
        break;
    default:
        return;
    }
    DWCi_ChangeScene(sceneoptmenu_endScene);
}

/* 0x02236070 endScene */
void sceneoptmenu_endScene(void)
{
    DWCi_BTNlDisable();
    DWCi_EFFlWait(8);
    DWCi_ChangeScene(sceneoptmenu_endScene1);
}

/* 0x02236000 endScene1 */
void sceneoptmenu_endScene1(void)
{
    if (DWCi_EFFlCheck(1) == 0) {
        if (sceneoptmenu_Choose) {
            DWCi_BTNlEnd();
        }
        DWCi_EFFlFade(3, 1, 1, 8);
        DWCi_EFFlFade(3, 0, 0x14, 8);
        DWCi_ChangeScene(sceneoptmenu_endScene2);
    }
}

/* 0x02235EC0 endScene2 */
void sceneoptmenu_endScene2(void)
{
    if (DWCi_EFFlCheck(1) == 0 && DWCi_EFFlCheck(0) == 0 && DWCi_BTNlIsEnd()) {
        DWCi_OBJlDelete(sceneoptmenu_Icon);
        DWCi_FOCUSlDelete();
        DWCi_COMMENTlDelete();
        DWCi_ARClRelease(sceneoptmenu_Palette);
        DWCi_GXlInvisible(1, 1);
        DWCi_GXlInvisible(0, 0x14);
        if (!sceneoptmenu_Choose) {
            DWCi_SetParam_(0, 0);
            DWCi_ChangeScene(DWCi_SceneMenu);
        } else {
            switch (sceneoptmenu_FocusPos) {
            case 0:
                DWCi_SetParam_(0, 1);
                DWCi_ChangeScene(DWCi_SceneOptInfo);
                break;
            case 1:
                DWCi_SetParam_(0, 1);
                DWCi_ChangeScene(DWCi_SceneOptErase);
                break;
            case 2:
                DWCi_SetParam_(0, 1);
                DWCi_ChangeScene(DWCi_SceneOptMovConfirm1);
                break;
            }
        }
    }
}

/* 0x02235E20 moveFocus: up (1) and down through the three buttons, round and round */
void sceneoptmenu_moveFocus(s32 direction)
{
    if (direction == 1) {
        sceneoptmenu_FocusPos = FX_ModS32(sceneoptmenu_FocusPos + 2, 3);
    } else {
        sceneoptmenu_FocusPos = FX_ModS32(sceneoptmenu_FocusPos + 1, 3);
    }
    DWCi_SNDlPlay(8);
    DWCi_FOCUSlDisp4(sceneoptmenu_R_FOCUS[sceneoptmenu_FocusPos].left, sceneoptmenu_R_FOCUS[sceneoptmenu_FocusPos].right, sceneoptmenu_R_FOCUS[sceneoptmenu_FocusPos].top,
                       sceneoptmenu_R_FOCUS[sceneoptmenu_FocusPos].bottom);
}

/* 0x02235DEC dispPush: lights up the chosen button */
void sceneoptmenu_dispPush(void)
{
    DWCi_SCREENlCopyPalette(sceneoptmenu_Palette, sceneoptmenu_PALETTE_NUM[sceneoptmenu_FocusPos], sceneoptmenu_PALETTE_NUM[sceneoptmenu_FocusPos]);
}
