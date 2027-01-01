/* sceneSetSelectWay.c (ov03, 0x022412C0): the choice of the way to set up a connection on the Wi-Fi setup screen (scenesetselectway.c of Nintendo's DWC utility):
 * search, AOSS, Rakuraku (in Japanese only) or by hand. Our own C; the order of the tables is from pokebw2,
 * lib/dwcutilui/src/scenesetselectway.c.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"
#include "ov03_w5o15.h"

enum { WAY_SEARCH, WAY_AOSS, WAY_RAKU, WAY_BY_HAND, WAYS };

/* what a move does: nothing, or back to the button of the lower row that the cursor came from */
#define MOVE_STAY -1
#define MOVE_BACK -2

/* 0x0224FFD4 */
const s8 scenesetselectway_MSG_IDX[6] = { 3, -1, -1, -1, -1, -1 }; /* where the connection's number stands in the message, by language */
/* without and with Rakuraku: where the cursor goes from each button to the left, up, right and down, where each is framed and touched */
/* 0x0224FFF4 */
const s8 scenesetselectway_MOVE_TBL[2][WAYS][4] = {
    { { -1, -2, -1, -2 }, { 3, 0, 3, 0 }, { -1, -1, -1, -1 }, { 1, 0, 1, 0 } },
    { { -1, -2, -1, -2 }, { 3, 0, 2, 0 }, { 1, 0, 3, 0 }, { 2, 0, 1, 0 } },
};
/* the public version has these two the other way round; the ROM shows this order */
/* 0x02250054 */
const Ov03Rect scenesetselectway_R_FOCUS[2][WAYS] = {
    { { 6, 30, 234, 78 }, { 6, 98, 112, 146 }, { 0, 0, 0, 0 }, { 128, 98, 234, 146 } },
    { { 6, 30, 234, 78 }, { 6, 98, 86, 146 }, { 102, 98, 182, 146 }, { 198, 98, 234, 146 } },
};
/* 0x02250014 */
const Ov03Rect scenesetselectway_R_TOUCH[2][WAYS] = {
    { { 8, 32, 248, 92 }, { 8, 100, 126, 160 }, { 0, 0, 0, 0 }, { 131, 100, 248, 160 } },
    { { 8, 32, 248, 92 }, { 8, 100, 100, 160 }, { 104, 100, 196, 160 }, { 200, 100, 248, 160 } },
};

/* 0x02253B18 */
s8 FocusLast; /* the button of the lower row that the cursor came from */
/* 0x02253B1C */
s8 scenesetselectway_FocusPos; /* the cursor */
/* 0x02253B20 */
u8 scenesetselectway_Choose; /* a button was chosen */
/* 0x02253B24 */
void *scenesetselectway_Palette; /* a palette that lights up the button chosen */

void scenesetselectway_dispPush(void);
void scenesetselectway_moveFocus(s32 direction);
void scenesetselectway_endScene2(void);
void scenesetselectway_endScene1(void);
void scenesetselectway_endScene(void);
void scenesetselectway_button(void);
void scenesetselectway_draw(void);
void scenesetselectway_input(void);
void scenesetselectway_procScene(void);
void scenesetselectway_procInit2(void);
void scenesetselectway_procInit1(void);
void scenesetselectway_procInit(void);
void scenesetselectway_initGraphics(void);

/* 0x02241A08 DWCi_SceneSetSelectWay */
void DWCi_SceneSetSelectWay(void)
{
    Ov03SettingsEdit *edit = DWCi_SETTIGNlGet();

    scenesetselectway_Choose = FALSE;
    if (FocusLast == WAY_SEARCH) {
        FocusLast = WAY_AOSS;
    }
    if (DWCi_Language() != 0) {
        if (scenesetselectway_FocusPos == WAY_RAKU) {
            scenesetselectway_FocusPos = WAY_SEARCH;
        }
        if (FocusLast == WAY_RAKU) {
            FocusLast = WAY_AOSS;
        }
    }
    scenesetselectway_initGraphics();
    DWCi_HLlLoadSet();
    DWCi_COMMENTlDispEx(0x32, scenesetselectway_MSG_IDX[DWCi_Language()], edit->index + 1);
    DWCi_CMNlStep(1);
    DWCi_FOCUSlDisp4(scenesetselectway_R_FOCUS[DWCi_Flag(1)][scenesetselectway_FocusPos].left,
                       scenesetselectway_R_FOCUS[DWCi_Flag(1)][scenesetselectway_FocusPos].right,
                       scenesetselectway_R_FOCUS[DWCi_Flag(1)][scenesetselectway_FocusPos].top,
                       scenesetselectway_R_FOCUS[DWCi_Flag(1)][scenesetselectway_FocusPos].bottom);
    DWCi_ChangeScene(scenesetselectway_procInit);
}

/* 0x02241914 initGraphics */
void scenesetselectway_initGraphics(void)
{
    char palettePath[] = "char/ybBgStep21.ncl.l";

    DWCi_CMNlLoadResource("char/jbBgStep2.ncg.l", GX_LoadBG2Char);
    DWCi_CMNlLoadResource("char/ybBgStep2.ncl.l", GX_LoadBGPltt);
    DWCi_CMNlLoadResource("char/jb3Way.nsc.l", GX_LoadBG2Scr);
    scenesetselectway_Palette = DWCi_ARClReadEx(DWCi_Char(palettePath), 0, 4);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x022418B8 procInit */
void scenesetselectway_procInit(void)
{
    DWCi_EFFlFade(2, 1, 1, 8);
    DWCi_EFFlFade(2, 0, 0x14, 8);
    DWCi_GXlVisible(1, 1);
    DWCi_GXlVisible(0, 0x14);
    DWCi_ChangeScene(scenesetselectway_procInit1);
}

/* 0x0224186C procInit1 */
void scenesetselectway_procInit1(void)
{
    if (DWCi_EFFlCheck(1) != 0) {
        return;
    }
    if (DWCi_EFFlCheck(0) != 0) {
        return;
    }
    DWCi_CMNlButton(0);
    DWCi_ChangeScene(scenesetselectway_procInit2);
}

/* 0x02241838 procInit2 */
void scenesetselectway_procInit2(void)
{
    if (DWCi_BTNlGet() == -2) {
        return;
    }
    DWCi_BTNlEnable();
    DWCi_ChangeScene(scenesetselectway_procScene);
}

/* 0x0224181C procScene */
void scenesetselectway_procScene(void)
{
    scenesetselectway_input();
    scenesetselectway_draw();
    scenesetselectway_button();
}

/* 0x02241674 input */
void scenesetselectway_input(void)
{
    u32 i;

    for (i = 0; i < WAYS; i++) {
        if (DWCi_TPlCheckTrigger(&scenesetselectway_R_TOUCH[DWCi_Flag(1)][i])) {
            DWCi_BTNlSet(1);
            scenesetselectway_FocusPos = i;
            DWCi_FOCUSlDisp4(scenesetselectway_R_FOCUS[DWCi_Flag(1)][scenesetselectway_FocusPos].left,
                               scenesetselectway_R_FOCUS[DWCi_Flag(1)][scenesetselectway_FocusPos].right,
                               scenesetselectway_R_FOCUS[DWCi_Flag(1)][scenesetselectway_FocusPos].top,
                               scenesetselectway_R_FOCUS[DWCi_Flag(1)][scenesetselectway_FocusPos].bottom);
            return;
        }
    }
    if (DWCi_IPTlCheckTrigger(1)) {
        DWCi_BTNlSet(1);
        return;
    }
    if (DWCi_IPTlCheckTrigger(2)) {
        DWCi_BTNlSet(0);
        return;
    }
    if (DWCi_IPTlCheckRepeat(0x40)) {
        scenesetselectway_moveFocus(1);
        return;
    }
    if (DWCi_IPTlCheckRepeat(0x80)) {
        scenesetselectway_moveFocus(3);
        return;
    }
    if (DWCi_IPTlCheckRepeat(0x20)) {
        scenesetselectway_moveFocus(0);
        return;
    }
    if (DWCi_IPTlCheckRepeat(0x10)) {
        scenesetselectway_moveFocus(2);
    }
}

/* 0x02241670 draw */
void scenesetselectway_draw(void)
{
}

/* 0x02241610 button */
void scenesetselectway_button(void)
{
    switch (DWCi_BTNlGet()) {
    case 0:
        DWCi_SNDlPlay(7);
        break;
    case 1:
        DWCi_SNDlPlay(6);
        scenesetselectway_dispPush();
        scenesetselectway_Choose = TRUE;
        break;
    default:
        return;
    }
    DWCi_ChangeScene(scenesetselectway_endScene);
}

/* 0x022415E8 endScene */
void scenesetselectway_endScene(void)
{
    DWCi_BTNlDisable();
    DWCi_EFFlWait(8);
    DWCi_ChangeScene(scenesetselectway_endScene1);
}

/* 0x02241578 endScene1 */
void scenesetselectway_endScene1(void)
{
    if (DWCi_EFFlCheck(1) != 0) {
        return;
    }
    if (scenesetselectway_Choose) {
        DWCi_BTNlEnd();
    }
    DWCi_EFFlFade(3, 1, 1, 8);
    DWCi_EFFlFade(3, 0, 0x14, 8);
    DWCi_ChangeScene(scenesetselectway_endScene2);
}

/* 0x02241418 endScene2 */
void scenesetselectway_endScene2(void)
{
    if (DWCi_EFFlCheck(1) != 0) {
        return;
    }
    if (DWCi_EFFlCheck(0) != 0) {
        return;
    }
    if (!DWCi_BTNlIsEnd()) {
        return;
    }
    DWCi_FOCUSlDelete();
    DWCi_COMMENTlDelete();
    DWCi_ARClRelease(scenesetselectway_Palette);
    DWCi_GXlInvisible(1, 1);
    DWCi_GXlInvisible(0, 0x14);
    if (!scenesetselectway_Choose) {
        DWCi_SetParam_(2, 0);
        DWCi_ChangeScene(DWCi_SceneSetSelectAp);
        return;
    }
    switch (scenesetselectway_FocusPos) {
    case WAY_SEARCH:
        DWCi_SetParam_(2, 1);
        DWCi_ChangeScene(DWCi_SceneSetSearch);
        break;
    case WAY_AOSS:
        DWCi_SetParam_(2, 1);
        DWCi_ChangeScene(DWCi_SceneSetAossButton);
        break;
    case WAY_RAKU:
        DWCi_SetParam_(2, 1);
        DWCi_ChangeScene(DWCi_SceneSetRakuReady);
        break;
    case WAY_BY_HAND:
        DWCi_SetParam_(2, 0);
        DWCi_SetParam2_(0, 0);
        DWCi_SetListReturn(1);
        DWCi_ChangeScene(DWCi_SceneSetList);
        break;
    }
}

/* 0x02241320 moveFocus: 0 = left, 1 = up, 2 = right, 3 = down */
void scenesetselectway_moveFocus(s32 direction)
{
    s32 cursor = scenesetselectway_FocusPos;
    s32 next = scenesetselectway_MOVE_TBL[DWCi_Flag(1)][cursor][direction];

    if (next == MOVE_STAY) {
        return;
    }
    if (next == WAY_SEARCH) {
        FocusLast = cursor;
    }
    if (next == MOVE_BACK) {
        scenesetselectway_FocusPos = FocusLast;
    } else {
        scenesetselectway_FocusPos = next;
    }
    DWCi_SNDlPlay(8);
    DWCi_FOCUSlDisp4(scenesetselectway_R_FOCUS[DWCi_Flag(1)][scenesetselectway_FocusPos].left,
                       scenesetselectway_R_FOCUS[DWCi_Flag(1)][scenesetselectway_FocusPos].right,
                       scenesetselectway_R_FOCUS[DWCi_Flag(1)][scenesetselectway_FocusPos].top,
                       scenesetselectway_R_FOCUS[DWCi_Flag(1)][scenesetselectway_FocusPos].bottom);
}

/* 0x022412C0 dispPush: lights up the button chosen */
void scenesetselectway_dispPush(void)
{
    u8 rows[WAYS] = { 1, 2, 3, 4 };

    DWCi_SCREENlCopyPalette(scenesetselectway_Palette, rows[scenesetselectway_FocusPos], rows[scenesetselectway_FocusPos]);
}
