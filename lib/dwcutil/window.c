/* window.c (ov03, 0x022461C8): a question over the main screen of the Wi-Fi setup, with none to two buttons (window.c of Nintendo's DWC utility):
 * it slides up from below, window 0 hides what lies under it. Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "ov03_util.h"
#include "ov03_w5o16.h"

#define WINDOW_LAYOUTS 6
#define WINDOW_TIMED 5 /* the layout without buttons, it closes by itself */

typedef struct {
    Ov03Cell *frame;
    Ov03Cell *textCell;
    Ov03Cell *buttons[2]; /* 0x08 */
    Ov03Text *text; /* 0x10 */
    Ov03Task *task; /* 0x14 */
    u16 frames; /* 0x18: how long the layout without buttons has been up */
    s8 brightness; /* 0x1a */
    s8 choice; /* 0x1b */
    u8 layout; /* 0x1c */
    u8 delay; /* 0x1d: frames since it was closed, before it slides down */
    u8 fade; /* 0x1e */
} Ov03Window;

/* 0x02250194 */
const Ov03Point C_CHAR = { 8, 8 }; /* the text in the frame */
/* one entry for each layout: how many buttons, the frame's cell */
/* 0x022501A0 */
const u8 window_BUTTON_NUM[WINDOW_LAYOUTS] = { 2, 1, 2, 1, 2, 0 };
/* 0x02250198 */
const u8 CELL_WINDOW[WINDOW_LAYOUTS] = { 0, 0, 0x46, 0x46, 0x4f, 0x2f };
/* 0x022501B0 */
const Ov03Rect R_WIN1 = { 4, 0x1d, 0xfc, 0x44 }; /* window 1 */
/* which of the two places each button takes, the button that A and B press (-1 = none), the buttons' cells and sizes */
/* 0x022501B8 */
const u8 window_POS_TBL[WINDOW_LAYOUTS - 1][2] = { { 0, 1 }, { 1, 0 }, { 0, 1 }, { 1, 0 }, { 0, 1 } };
/* 0x022501C4 */
const s8 IPT_KEY[WINDOW_LAYOUTS - 1][2] = { { 1, 0 }, { 0, -1 }, { 1, 0 }, { 0, -1 }, { 1, 0 } };
/* 0x022501D0 */
const u8 window_CELL_BUTTON[WINDOW_LAYOUTS - 1][2] = { { 0x1b, 0x19 }, { 0x57, 0 }, { 0x23, 0x1d }, { 0x59, 0 }, { 0x23, 0x1d } };
/* 0x022501DC */
const Ov03Point window_S_BUTTON[WINDOW_LAYOUTS - 1] = { { 0x6c, 0x10 }, { 0x6c, 0x10 }, { 0x78, 0x10 }, { 0x78, 0x10 }, { 0x78, 0x10 } };
/* the size of the text, the place of the frame, the size of window 0, the places of the buttons */
/* 0x022501F0 */
const Ov03Point S_CHAR[WINDOW_LAYOUTS] = {
    { 0xd8, 0x50 }, { 0xd8, 0x50 }, { 0xe6, 0x4f }, { 0xe6, 0x4f }, { 0xe6, 0x48 }, { 0xda, 0x5c },
};
/* 0x02250208 */
const Ov03Point C_WIN[WINDOW_LAYOUTS] = {
    { 0x0b, 0x27 }, { 0x0b, 0x27 }, { 0x04, 0x4c }, { 0x04, 0x4c }, { 0x04, 0x54 }, { 0x0b, 0x27 },
};
/* 0x02250220 */
const Ov03Point S_WIN[WINDOW_LAYOUTS] = {
    { 0xea, 0x72 }, { 0xea, 0x72 }, { 0xf8, 0x70 }, { 0xf8, 0x70 }, { 0x64, 0x70 }, { 0xea, 0x72 },
};
/* 0x02250238 */
const Ov03Point window_C_BUTTON[WINDOW_LAYOUTS - 1][2] = {
    { { 0x10, 0x84 }, { 0x84, 0x84 } }, { { 0x10, 0x84 }, { 0x84, 0x84 } }, { { 0x09, 0xa7 }, { 0x83, 0xa7 } },
    { { 0x09, 0xa7 }, { 0x83, 0xa7 } }, { { 0x09, 0xa7 }, { 0x83, 0xa7 } },
};
/* 0x02253B64 */
Ov03Window *MemWin;

void window_taskEnd3(Ov03Task *task, void *arg);
void window_taskEnd2(Ov03Task *task, void *arg);
void window_taskEnd1(Ov03Task *task, void *arg);
void window_taskEnd(Ov03Task *task, void *arg);
void pushButton(s32 button);
void dispCell(Ov03Cell *cell, s32 top);
void window_disp(s32 y);
void taskMain1(Ov03Task *task, void *arg);
void window_taskMain(Ov03Task *task, void *arg);
void taskMove(Ov03Task *task, void *arg);
void taskV(Ov03Task *task, void *arg);

/* 0x02246A40 DWCi_WINlInitEx */
void DWCi_WINlInitEx(s32 msgIndex, s32 layout, s32 fade, s32 slot, s32 value)
{
    u8 textEffects[WINDOW_LAYOUTS] = { 1, 1, 0, 0, 1, 1 }; /* 022501A8: whether window 1 has the colour effect */
    s32 textObjCount;
    u16 *str;
    s32 i;

    str = DWCi_MSGlGetEx(DWCiMsgCmn, msgIndex, slot, value);
    MemWin = DWCi_HEAPlAllocEx(sizeof(Ov03Window), 4);
    MemWin->layout = layout;
    MemWin->choice = -2;
    MemWin->fade = fade;
    G2x_SetBlendBrightness_(&reg_G2_BLDCNT, 0x1f, 0);
    MemWin->frame = DWCi_CEINlSetExCell(0, CELL_WINDOW[layout], 0);
    DWCi_CELLlSetPosition(MemWin->frame, -1, 0x100, 0);
    DWCi_CELLlSetPriority(MemWin->frame, -1, 0);
    for (i = 0; i < window_BUTTON_NUM[layout]; i++) {
        MemWin->buttons[i] = DWCi_CEINlSetExCell(0, window_CELL_BUTTON[layout][i], 0);
        DWCi_CELLlSetPosition(MemWin->buttons[i], -1, 0x100, 0);
        DWCi_CELLlSetPriority(MemWin->buttons[i], -1, 0);
    }
    MemWin->text = DWCi_FNTlFormEx(0, 0x20, 0xc, 1, &textObjCount, 0);
    MemWin->textCell = DWCi_CELLlForm(0, textObjCount, 0);
    DWCi_FNTlDrawRect(MemWin->text, 0, 0, S_CHAR[layout].x, S_CHAR[layout].y, 2, DWCi_CMNlFontFlag(), str);
    DWCi_FNTlDisp(MemWin->text, 0x100, 0, MemWin->textCell, 0);
    DWCi_GXlSetWndPlane(0, 0, 0x1f, 0);
    DWCi_GXlSetWndPlane(0, 1, 0x1f, textEffects[MemWin->layout]);
    DWCi_GXlSetWndPlane(0, 3, 0x1f, 1);
    DWCi_GXlSetWndPosition(0, 1, &R_WIN1);
    window_disp(0xc0);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0xe000) | (3 << 13);
    if (fade) {
        MemWin->task = DWCi_TSKlForm(1, taskV, 0, 0x78);
    } else {
        MemWin->task = DWCi_TSKlForm(1, taskMove, 0, 0x78);
    }
}

/* 0x022469F4 DWCi_WINlEnd */
void DWCi_WINlEnd(void)
{
    DWCi_TSKlDelete(0, MemWin->task);
    MemWin->task = DWCi_TSKlForm(1, window_taskEnd, 0, 0x78);
}

/* 0x022469E0 DWCi_WINlGet */
s32 DWCi_WINlGet(void)
{
    return MemWin->choice;
}

/* 0x022469C4 DWCi_WINlIsInit */
BOOL DWCi_WINlIsInit(void)
{
    return MemWin != 0;
}

/* 0x02246964 taskV: darkens the screen behind the window */
void taskV(Ov03Task *task, void *arg)
{
    MemWin->brightness--;
    G2x_ChangeBlendBrightness_(&reg_G2_BLDCNT, MemWin->brightness);
    if (MemWin->brightness > -12) {
        return;
    }
    DWCi_TSKlChangeFunc(task, taskMove);
}

/* 0x02246880 taskMove: 12 pixels up a frame */
void taskMove(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    DWCi_CELLlGetPosition(MemWin->frame, 0, &x, &y);
    y = y - 12;
    if (y > C_WIN[MemWin->layout].y) {
        window_disp(y);
        return;
    }
    window_disp(C_WIN[MemWin->layout].y);
    if (MemWin->layout == WINDOW_TIMED) {
        MemWin->task = DWCi_TSKlForm(0, taskMain1, 0, 0x78);
    } else {
        MemWin->task = DWCi_TSKlForm(0, window_taskMain, 0, 0x78);
    }
    DWCi_TSKlDelete(1, task);
}

/* 0x02246728 taskMain (public code, no C of ours): a touch on a button, or A or B, chooses it */
void window_taskMain(Ov03Task *task, void *arg)
{
    Ov03Rect rect;
    s32 i;

    for (i = 0; i < window_BUTTON_NUM[MemWin->layout]; i++) {
        DWCi_Coord2Rect(&window_C_BUTTON[MemWin->layout][window_POS_TBL[MemWin->layout][i]],
                           &window_S_BUTTON[MemWin->layout], &rect);
        if (DWCi_TPlCheckTrigger(&rect)) {
            MemWin->choice = i;
            break;
        }
    }
    if (DWCi_IPTlCheckTrigger(1)) {
        MemWin->choice = IPT_KEY[MemWin->layout][0];
    }
    if (DWCi_IPTlCheckTrigger(2)) {
        MemWin->choice = IPT_KEY[MemWin->layout][1];
    }
    for (i = 0; i < window_BUTTON_NUM[MemWin->layout]; i++) {
        if (i == MemWin->choice) {
            pushButton(i);
            return;
        }
    }
    MemWin->choice = -1;
}

/* 0x022466B0 taskMain1: the layout without buttons stays for 120 frames */
void taskMain1(Ov03Task *task, void *arg)
{
    MemWin->choice = -1;
    MemWin->frames++;
    if (MemWin->frames < 0x78) {
        return;
    }
    DWCi_TSKlDelete(0, task);
    MemWin->task = DWCi_TSKlForm(1, window_taskEnd, 0, 0x78);
}

/* 0x022464FC disp: the top of the frame goes to y, with the text, the buttons and window 0 */
void window_disp(s32 y)
{
    s32 i;
    s32 top;
    s32 bottom;
    Ov03Rect rect;

    DWCi_CELLlSetPosition(MemWin->frame, -1, C_WIN[MemWin->layout].x, y);
    DWCi_CELLlSetPosition(MemWin->textCell, -1, C_CHAR.x + C_WIN[MemWin->layout].x, y + C_CHAR.y);
    dispCell(MemWin->frame, y);
    dispCell(MemWin->textCell, y);
    for (i = 0; i < window_BUTTON_NUM[MemWin->layout]; i++) {
        DWCi_CELLlSetPosition(MemWin->buttons[i], -1, window_C_BUTTON[MemWin->layout][window_POS_TBL[MemWin->layout][i]].x,
                           y + window_C_BUTTON[MemWin->layout][window_POS_TBL[MemWin->layout][i]].y -
                               C_WIN[MemWin->layout].y);
        dispCell(MemWin->buttons[i], y);
    }
    top = y & 0xff;
    if (top >= 0xc0) {
        bottom = 0;
        top = 0;
    } else {
        bottom = top + S_WIN[MemWin->layout].y;
    }
    if (bottom > 0xc0) {
        bottom = 0xc0;
    }
    DWCi_InputRect(C_WIN[MemWin->layout].x, top,
                       C_WIN[MemWin->layout].x + S_WIN[MemWin->layout].x, bottom, &rect);
    DWCi_GXlSetWndPosition(0, 0, &rect);
}

/* 0x02246470 dispCell: hides the sprites above top or below the screen */
void dispCell(Ov03Cell *cell, s32 top)
{
    s32 x;
    s32 y;
    s32 count;
    s32 i;
    s32 effect;

    count = DWCi_CELLlGetObjNum(cell);
    for (i = 0; i < count; i++) {
        DWCi_CELLlGetPosition(cell, i, &x, &y);
        if (y >= top && y < 0xc0) {
            effect = 0;
        } else {
            effect = 0x200;
        }
        DWCi_CELLlSetEffect(cell, i, effect, 0);
    }
}

/* 0x022463B0 pushButton: lights the button chosen */
void pushButton(s32 button)
{
    DWCi_CEINlSet(0, window_CELL_BUTTON[MemWin->layout][button] + 1, DWCi_CELLlGetObj(MemWin->buttons[button], 0));
    DWCi_CELLlSetPosition(MemWin->buttons[button], -1,
                       window_C_BUTTON[MemWin->layout][window_POS_TBL[MemWin->layout][button]].x,
                       window_C_BUTTON[MemWin->layout][window_POS_TBL[MemWin->layout][button]].y);
    DWCi_CELLlSetPriority(MemWin->buttons[button], -1, 0);
}

/* 0x02246368 taskEnd */
void window_taskEnd(Ov03Task *task, void *arg)
{
    MemWin->delay++;
    if (MemWin->delay < 8) {
        return;
    }
    DWCi_TSKlChangeFunc(task, window_taskEnd1);
}

/* 0x022462D8 taskEnd1: 12 pixels down a frame */
void window_taskEnd1(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    DWCi_CELLlGetPosition(MemWin->frame, 0, &x, &y);
    y = y + 12;
    window_disp(y);
    if (y < 0xc0) {
        return;
    }
    if (MemWin->fade != 0) {
        DWCi_TSKlChangeFunc(task, window_taskEnd2);
        return;
    }
    DWCi_TSKlChangeFunc(task, window_taskEnd3);
}

/* 0x0224627C taskEnd2: the screen gets bright again */
void window_taskEnd2(Ov03Task *task, void *arg)
{
    MemWin->brightness++;
    G2x_ChangeBlendBrightness_(&reg_G2_BLDCNT, MemWin->brightness);
    if (MemWin->brightness < 0) {
        return;
    }
    DWCi_TSKlChangeFunc(task, window_taskEnd3);
}

/* 0x022461C8 taskEnd3 */
void window_taskEnd3(Ov03Task *task, void *arg)
{
    s32 i;

    reg_GX_DISPCNT = reg_GX_DISPCNT & ~0xe000;
    DWCi_CELLlDelete(MemWin->frame);
    DWCi_CELLlDelete(MemWin->textCell);
    for (i = 0; i < window_BUTTON_NUM[MemWin->layout]; i++) {
        if (MemWin->buttons[i] != 0) {
            DWCi_CELLlDelete(MemWin->buttons[i]);
        }
    }
    DWCi_FNTlDelete(MemWin->text);
    DWCi_TSKlDelete(1, task);
    DWCi_HEAPlFree_(&MemWin);
}
