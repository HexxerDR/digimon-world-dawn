/* sceneSetSelectAp.c (ov03, 0x0224045C): the choice of the connection on the Wi-Fi setup screen (scenesetselectap.c of Nintendo's DWC utility): three
 * connections with a button to erase each, and the Nintendo Wi-Fi USB Connector. Our own C, but for one function:
 * Public code: pokebw2, lib/dwcutilui/src/scenesetselectap.c for 0x02240E04, with our names.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"
#include "ov03_w5o15.h"

/* the buttons, as the cursor goes over them */
enum { BUTTON_CONNECTION0, BUTTON_CONNECTION1, BUTTON_CONNECTION2, BUTTON_USB, BUTTON_ERASE0, BUTTON_ERASE1, BUTTON_ERASE2, BUTTONS };
#define CONNECTIONS 3

enum { END_NOT_YET, END_CHOSEN, END_CANCELLED };

typedef struct {
    void *palette; /* lights up the button chosen */
    Ov03Cell *buttons[CONNECTIONS]; /* 0x04 */
    Ov03Cell *eraseButtons[CONNECTIONS]; /* 0x10: 0 = the connection is not in use */
    u8 column; /* 0x1c: where the USB button goes back to */
    u8 end; /* 0x1d */
} Ov03ApScene;

/* In the order in which they stand in the ROM, as in scenesetlist.c (0223C338). It gives the ROM's layout, but is not proven to be the
 * original one; the public version's order belongs to the DSi's layout and does not give this one. */
/* 0x0224FF1C */
const u8 CN_SET[4] = { 0x13, 0x14, 0x12, 0x56 }; /* a connection's button by the way it was set up, 3 = not in use */
/* 0x0224FF28 */
const s8 scenesetselectap_MSG_IDX[6] = { 3, 45, 39, 29, 50, 48 }; /* where the connection's number stands in the question, by language */
/* 0x0224FF48 */
const u16 C_CELL[CONNECTIONS * 2][2] = { { 8, 48 }, { 90, 48 }, { 172, 48 }, { 12, 88 }, { 94, 88 }, { 176, 88 } };
/* left, top, right, bottom: where each button is touched, and where the cursor frames it */
/* 0x0224FF60 */
const Ov03Rect scenesetselectap_R_TOUCH[BUTTONS] = {
    { 8, 32, 84, 86 }, { 90, 32, 166, 86 }, { 172, 32, 248, 86 }, { 8, 120, 248, 160 },
    { 8, 84, 84, 112 }, { 90, 84, 166, 112 }, { 172, 84, 248, 112 },
};
/* 0x0224FF98 */
const Ov03Rect scenesetselectap_R_FOCUS[BUTTONS] = {
    { 6, 30, 70, 72 }, { 88, 30, 152, 72 }, { 170, 30, 234, 72 }, { 6, 118, 234, 146 },
    { 9, 84, 67, 112 }, { 91, 84, 149, 112 }, { 173, 84, 231, 112 },
};

/* 0x02253B10 */
u8 scenesetselectap_FocusPos; /* the cursor */
/* 0x02253B14 */
Ov03ApScene *MemSssa;

void scenesetselectap_dispPush(void);
void procErase1(void);
void procErase(void);
void dispPushClear(void);
void scenesetselectap_moveFocus(s32 direction);
void scenesetselectap_dispFocus(void);
void scenesetselectap_endScene2(void);
void scenesetselectap_endScene1(void);
void scenesetselectap_endScene(void);
void scenesetselectap_button(void);
void scenesetselectap_draw(void);
void scenesetselectap_input(void);
void scenesetselectap_procScene(void);
void scenesetselectap_procInit2(void);
void scenesetselectap_procInit1(void);
void scenesetselectap_procInit(void);
void initObj(void);
void scenesetselectap_initGraphics(void);

/* 0x02241258 DWCi_SceneSetSelectAp */
void DWCi_SceneSetSelectAp(void)
{
    MemSssa = DWCi_HEAPlAllocEx(sizeof(Ov03ApScene), 4);
    MemSssa->end = END_NOT_YET;
    scenesetselectap_initGraphics();
    DWCi_HLlLoad(1);
    DWCi_COMMENTlDispEx(0x2f, -1, 0);
    DWCi_CMNlStep(0);
    initObj();
    scenesetselectap_dispFocus();
    DWCi_ChangeScene(scenesetselectap_procInit);
}

/* 0x02241140 initGraphics */
void scenesetselectap_initGraphics(void)
{
    char palettePath[] = "char/ybBgStep11.ncl.l";

    DWCi_CMNlLoadResource("char/ybObjWay.ncl.l", GX_LoadOBJPltt);
    DWCi_CMNlLoadResource("char/jbBgStep1.ncg.l", GX_LoadBG2Char);
    DWCi_CMNlLoadResource("char/jbBgStep1.ncl.l", GX_LoadBGPltt);
    DWCi_CMNlLoadResource("char/jb2Ap.nsc.l", GX_LoadBG2Scr);
    MemSssa->palette = DWCi_ARClReadEx(DWCi_Char(palettePath), 0, 4);
    DWCi_GXlVisible(1, 0x10);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x02241024 initObj */
void initObj(void)
{
    s32 status;
    s32 i;

    for (i = 0; i < CONNECTIONS; i++) {
        status = DWCi_SETTINGlGetSetType(i);
        if (status == OV03_SETUP_NONE) {
            status = 3;
        } else {
            s32 pos = i + CONNECTIONS;

            MemSssa->eraseButtons[i] = DWCi_CEINlSetExCell(0, 0x11, 1);
            DWCi_CELLlSetPosition(MemSssa->eraseButtons[i], -1, C_CELL[pos][0], C_CELL[pos][1]);
            DWCi_CELLlSetPriority(MemSssa->eraseButtons[i], -1, 3);
        }
        MemSssa->buttons[i] = DWCi_CEINlSetExCell(0, CN_SET[status], 1);
        DWCi_CELLlSetPosition(MemSssa->buttons[i], -1, C_CELL[i][0], C_CELL[i][1]);
        DWCi_CELLlSetPriority(MemSssa->buttons[i], -1, 3);
    }
}

/* 0x02240FC8 procInit */
void scenesetselectap_procInit(void)
{
    DWCi_EFFlFade(2, 1, 1, 8);
    DWCi_EFFlFade(2, 0, 0x14, 8);
    DWCi_GXlVisible(1, 1);
    DWCi_GXlVisible(0, 0x14);
    DWCi_ChangeScene(scenesetselectap_procInit1);
}

/* 0x02240F7C procInit1 */
void scenesetselectap_procInit1(void)
{
    if (DWCi_EFFlCheck(1) != 0) {
        return;
    }
    if (DWCi_EFFlCheck(0) != 0) {
        return;
    }
    DWCi_CMNlButton(0);
    DWCi_ChangeScene(scenesetselectap_procInit2);
}

/* 0x02240F38 procInit2 */
void scenesetselectap_procInit2(void)
{
    if (DWCi_BTNlGet() == -2) {
        return;
    }
    if (DWCi_STEPlGet() == 1) {
        return;
    }
    DWCi_BTNlEnable();
    DWCi_ChangeScene(scenesetselectap_procScene);
}

/* 0x02240F1C procScene */
void scenesetselectap_procScene(void)
{
    scenesetselectap_input();
    scenesetselectap_draw();
    scenesetselectap_button();
}

/* 0x02240E04 input (public code) */
void scenesetselectap_input(void)
{
    u32 i;

    for (i = 0; i < BUTTONS; i++) {
        if (DWCi_TPlCheckTrigger(&scenesetselectap_R_TOUCH[i])) {
            DWCi_BTNlSet(1);
            scenesetselectap_FocusPos = i;
            scenesetselectap_dispFocus();
            return;
        }
    }
    if (DWCi_IPTlCheckTrigger(1)) {
        DWCi_BTNlSet(1);
    } else if (DWCi_IPTlCheckTrigger(2)) {
        DWCi_BTNlSet(0);
    } else if (DWCi_IPTlCheckRepeat(0x40)) {
        scenesetselectap_moveFocus(1);
    } else if (DWCi_IPTlCheckRepeat(0x80)) {
        scenesetselectap_moveFocus(3);
    } else if (DWCi_IPTlCheckRepeat(0x20)) {
        scenesetselectap_moveFocus(0);
    } else if (DWCi_IPTlCheckRepeat(0x10)) {
        scenesetselectap_moveFocus(2);
    }
}

/* 0x02240E00 draw */
void scenesetselectap_draw(void)
{
}

/* 0x02240CC4 button: B goes back to the menu, or ends the utility if it was started for the settings */
void scenesetselectap_button(void)
{
    s32 index;

    switch (DWCi_BTNlGet()) {
    case 0:
        switch (DWCi_Entry()) {
        case 0:
            DWCi_SNDlPlay(7);
            MemSssa->end = END_CANCELLED;
            break;
        case 1:
            DWCi_BTNlDisable();
            DWCi_ChangeScene(DWCi_SceneEnd);
            return;
        }
        break;
    case 1:
        MemSssa->end = END_CHOSEN;
        if (scenesetselectap_FocusPos >= BUTTON_ERASE0) {
            index = scenesetselectap_FocusPos - BUTTON_ERASE0;
            if (DWCi_SETTINGlGetSetType(index) == OV03_SETUP_NONE) {
                DWCi_SNDlPlay(9);
                DWCi_BTNlSetForce(-1);
                return;
            }
            DWCi_SNDlPlay(6);
            DWCi_WINlInitEx(0x46, 0, 1, scenesetselectap_MSG_IDX[DWCi_Language()], index + 1);
            dispPushClear();
            DWCi_BTNlDisable();
            DWCi_ChangeScene(procErase);
            return;
        }
        if (scenesetselectap_FocusPos <= BUTTON_CONNECTION2) {
            DWCi_SETTINGlSetSetting(scenesetselectap_FocusPos);
        }
        DWCi_SNDlPlay(6);
        scenesetselectap_dispPush();
        break;
    default:
        return;
    }
    DWCi_ChangeScene(scenesetselectap_endScene);
}

/* 0x02240C80 endScene */
void scenesetselectap_endScene(void)
{
    if (MemSssa->end == END_CANCELLED) {
        DWCi_STEPlEnd();
    }
    DWCi_BTNlDisable();
    DWCi_EFFlWait(8);
    DWCi_ChangeScene(scenesetselectap_endScene1);
}

/* 0x02240BE8 endScene1 */
void scenesetselectap_endScene1(void)
{
    if (DWCi_EFFlCheck(1) != 0) {
        return;
    }
    if (MemSssa->end == END_CHOSEN) {
        if (scenesetselectap_FocusPos == BUTTON_USB || OV03_CONNECTION(DWCi_SETTIGNlGet())->setType != OV03_SETUP_NONE) {
            DWCi_BTNlEnd();
        }
    }
    DWCi_EFFlFade(3, 1, 1, 8);
    DWCi_EFFlFade(3, 0, 0x14, 8);
    DWCi_ChangeScene(scenesetselectap_endScene2);
}

/* 0x02240A28 endScene2 */
void scenesetselectap_endScene2(void)
{
    u32 i;

    if (DWCi_EFFlCheck(1) != 0) {
        return;
    }
    if (DWCi_EFFlCheck(0) != 0) {
        return;
    }
    if (!DWCi_STEPlIsEnd()) {
        return;
    }
    if (!DWCi_BTNlIsEnd()) {
        return;
    }
    for (i = 0; i < CONNECTIONS; i++) {
        if (MemSssa->buttons[i] != 0) {
            DWCi_CELLlDelete(MemSssa->buttons[i]);
        }
    }
    for (i = 0; i < CONNECTIONS; i++) {
        if (MemSssa->eraseButtons[i] != 0) {
            DWCi_CELLlDelete(MemSssa->eraseButtons[i]);
        }
    }
    DWCi_FOCUSlDelete();
    DWCi_COMMENTlDelete();
    DWCi_ARClRelease(MemSssa->palette);
    DWCi_CMNlLoadResource("char/ybObjMain.ncl.l", GX_LoadOBJPltt);
    DWCi_GXlInvisible(1, 1);
    DWCi_GXlInvisible(0, 0x14);
    if (MemSssa->end == END_CANCELLED) {
        DWCi_SetParam_(0, 0);
        DWCi_ChangeScene(DWCi_SceneMenu);
    } else {
        switch (scenesetselectap_FocusPos) {
        case BUTTON_CONNECTION0:
        case BUTTON_CONNECTION1:
        case BUTTON_CONNECTION2:
            DWCi_SetParam_(2, 0);
            if (OV03_CONNECTION(DWCi_SETTIGNlGet())->setType == OV03_SETUP_NONE) {
                DWCi_ChangeScene(DWCi_SceneSetSelectWay);
            } else {
                DWCi_SetParam2_(0, 0);
                DWCi_SetListReturn(0);
                DWCi_ChangeScene(DWCi_SceneSetList);
            }
            break;
        case BUTTON_USB:
            DWCi_SetParam_(2, 1);
            DWCi_ChangeScene(DWCi_SceneSetUsbReady);
            break;
        }
    }
    DWCi_HEAPlFree_(&MemSssa);
}

/* 0x022409A0 dispFocus */
void scenesetselectap_dispFocus(void)
{
    if (scenesetselectap_FocusPos < BUTTON_ERASE0) {
        DWCi_FOCUSlDisp4(scenesetselectap_R_FOCUS[scenesetselectap_FocusPos].left, scenesetselectap_R_FOCUS[scenesetselectap_FocusPos].right, scenesetselectap_R_FOCUS[scenesetselectap_FocusPos].top,
                           scenesetselectap_R_FOCUS[scenesetselectap_FocusPos].bottom);
        return;
    }
    DWCi_FOCUSlDisp(0, scenesetselectap_R_FOCUS[scenesetselectap_FocusPos].left, scenesetselectap_R_FOCUS[scenesetselectap_FocusPos].right, scenesetselectap_R_FOCUS[scenesetselectap_FocusPos].top);
}

/* 0x02240780 moveFocus: 0 = left, 1 = up, 2 = right, 3 = down */
void scenesetselectap_moveFocus(s32 direction)
{
    u8 column;
    s32 erase;
    BOOL moved = TRUE;

    switch (scenesetselectap_FocusPos) {
    case BUTTON_CONNECTION0:
        MemSssa->column = 0;
        if (direction == 0) {
            scenesetselectap_FocusPos = BUTTON_CONNECTION2;
        } else if (direction == 2) {
            scenesetselectap_FocusPos = BUTTON_CONNECTION1;
        } else if (direction == 1) {
            scenesetselectap_FocusPos = BUTTON_USB;
        } else {
            scenesetselectap_FocusPos = BUTTON_ERASE0;
        }
        break;
    case BUTTON_CONNECTION1:
        MemSssa->column = 1;
        if (direction == 0) {
            scenesetselectap_FocusPos = BUTTON_CONNECTION0;
        } else if (direction == 2) {
            scenesetselectap_FocusPos = BUTTON_CONNECTION2;
        } else if (direction == 1) {
            scenesetselectap_FocusPos = BUTTON_USB;
        } else {
            scenesetselectap_FocusPos = BUTTON_ERASE1;
        }
        break;
    case BUTTON_CONNECTION2:
        MemSssa->column = 2;
        if (direction == 0) {
            scenesetselectap_FocusPos = BUTTON_CONNECTION1;
        } else if (direction == 2) {
            scenesetselectap_FocusPos = BUTTON_CONNECTION0;
        } else if (direction == 1) {
            scenesetselectap_FocusPos = BUTTON_USB;
        } else {
            scenesetselectap_FocusPos = BUTTON_ERASE2;
        }
        break;
    case BUTTON_USB:
        column = MemSssa->column;
        erase = column + BUTTON_ERASE0;
        if (direction == 1) {
            scenesetselectap_FocusPos = erase;
        } else if (direction == 3) {
            scenesetselectap_FocusPos = column;
        } else {
            moved = FALSE;
        }
        break;
    case BUTTON_ERASE0:
        MemSssa->column = 0;
        if (direction == 0) {
            scenesetselectap_FocusPos = BUTTON_ERASE2;
        } else if (direction == 2) {
            scenesetselectap_FocusPos = BUTTON_ERASE1;
        } else if (direction == 1) {
            scenesetselectap_FocusPos = BUTTON_CONNECTION0;
        } else {
            scenesetselectap_FocusPos = BUTTON_USB;
        }
        break;
    case BUTTON_ERASE1:
        MemSssa->column = 1;
        if (direction == 0) {
            scenesetselectap_FocusPos = BUTTON_ERASE0;
        } else if (direction == 2) {
            scenesetselectap_FocusPos = BUTTON_ERASE2;
        } else if (direction == 1) {
            scenesetselectap_FocusPos = BUTTON_CONNECTION1;
        } else {
            scenesetselectap_FocusPos = BUTTON_USB;
        }
        break;
    case BUTTON_ERASE2:
        MemSssa->column = 2;
        if (direction == 0) {
            scenesetselectap_FocusPos = BUTTON_ERASE1;
        } else if (direction == 2) {
            scenesetselectap_FocusPos = BUTTON_ERASE0;
        } else if (direction == 1) {
            scenesetselectap_FocusPos = BUTTON_CONNECTION2;
        } else {
            scenesetselectap_FocusPos = BUTTON_USB;
        }
        break;
    }
    if (moved) {
        DWCi_SNDlPlay(8);
        scenesetselectap_dispFocus();
    }
}

/* 0x022406E8 dispPushClear: shows the erase button pressed */
void dispPushClear(void)
{
    s32 index = scenesetselectap_FocusPos - BUTTON_ERASE0;

    DWCi_CEINlSet(0, 0x32, DWCi_CELLlGetObj(MemSssa->eraseButtons[index], 0));
    DWCi_CELLlSetPosition(MemSssa->eraseButtons[index], -1, C_CELL[index + 3][0], C_CELL[index + 3][1]);
    DWCi_CELLlSetPriority(MemSssa->eraseButtons[index], -1, 3);
}

/* 0x02240570 procErase: the answer to the question */
void procErase(void)
{
    s32 index = scenesetselectap_FocusPos - BUTTON_ERASE0;

    switch (DWCi_WINlGet()) {
    case 1:
        DWCi_SNDlPlay(0xe);
        DWCi_SETTINGlErasePage(index);
        DWCi_CEINlSet(0, CN_SET[3], DWCi_CELLlGetObj(MemSssa->buttons[index], 0));
        DWCi_CELLlSetPosition(MemSssa->buttons[index], -1, C_CELL[index][0], C_CELL[index][1]);
        DWCi_CELLlSetPriority(MemSssa->buttons[index], -1, 3);
        DWCi_CELLlDelete(MemSssa->eraseButtons[index]);
        MemSssa->eraseButtons[index] = 0;
        break;
    case 0:
        DWCi_SNDlPlay(7);
        DWCi_CEINlSet(0, 0x11, DWCi_CELLlGetObj(MemSssa->eraseButtons[index], 0));
        DWCi_CELLlSetPosition(MemSssa->eraseButtons[index], -1, C_CELL[index + 3][0], C_CELL[index + 3][1]);
        DWCi_CELLlSetPriority(MemSssa->eraseButtons[index], -1, 3);
        break;
    default:
        return;
    }
    DWCi_WINlEnd();
    DWCi_ChangeScene(procErase1);
}

/* 0x02240540 procErase1 */
void procErase1(void)
{
    if (!DWCi_WINlIsInit()) {
        DWCi_BTNlEnable();
        DWCi_ChangeScene(scenesetselectap_procScene);
    }
}

/* 0x0224045C dispPush: lights up the button chosen */
void scenesetselectap_dispPush(void)
{
    u8 rows[4] = { 3, 4, 5, 7 };
    u8 palettes[4] = { 10, 9, 11, 6 };
    s32 status;

    if (scenesetselectap_FocusPos > BUTTON_USB) {
        return;
    }
    DWCi_SCREENlCopyPalette(MemSssa->palette, rows[scenesetselectap_FocusPos], rows[scenesetselectap_FocusPos]);
    if (scenesetselectap_FocusPos == BUTTON_USB) {
        return;
    }
    status = DWCi_SETTINGlGetSetType(scenesetselectap_FocusPos);
    if (status > 2) {
        status = 3;
    }
    DWCi_CELLlSetPalette(MemSssa->buttons[scenesetselectap_FocusPos], -1, 0, palettes[status]);
}
