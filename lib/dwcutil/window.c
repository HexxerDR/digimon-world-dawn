/* ov03_022461c8: a question over the main screen of the Wi-Fi setup, with none to two buttons (window.c of Nintendo's DWC utility):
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

const Ov03Point data_02250194 = { 8, 8 }; /* the text in the frame */
/* one entry for each layout: how many buttons, the frame's cell */
const u8 data_022501A0[WINDOW_LAYOUTS] = { 2, 1, 2, 1, 2, 0 };
const u8 data_02250198[WINDOW_LAYOUTS] = { 0, 0, 0x46, 0x46, 0x4f, 0x2f };
const Ov03Rect data_022501B0 = { 4, 0x1d, 0xfc, 0x44 }; /* window 1 */
/* which of the two places each button takes, the button that A and B press (-1 = none), the buttons' cells and sizes */
const u8 data_022501B8[WINDOW_LAYOUTS - 1][2] = { { 0, 1 }, { 1, 0 }, { 0, 1 }, { 1, 0 }, { 0, 1 } };
const s8 data_022501C4[WINDOW_LAYOUTS - 1][2] = { { 1, 0 }, { 0, -1 }, { 1, 0 }, { 0, -1 }, { 1, 0 } };
const u8 data_022501D0[WINDOW_LAYOUTS - 1][2] = { { 0x1b, 0x19 }, { 0x57, 0 }, { 0x23, 0x1d }, { 0x59, 0 }, { 0x23, 0x1d } };
const Ov03Point data_022501DC[WINDOW_LAYOUTS - 1] = { { 0x6c, 0x10 }, { 0x6c, 0x10 }, { 0x78, 0x10 }, { 0x78, 0x10 }, { 0x78, 0x10 } };
/* the size of the text, the place of the frame, the size of window 0, the places of the buttons */
const Ov03Point data_022501F0[WINDOW_LAYOUTS] = {
    { 0xd8, 0x50 }, { 0xd8, 0x50 }, { 0xe6, 0x4f }, { 0xe6, 0x4f }, { 0xe6, 0x48 }, { 0xda, 0x5c },
};
const Ov03Point data_02250208[WINDOW_LAYOUTS] = {
    { 0x0b, 0x27 }, { 0x0b, 0x27 }, { 0x04, 0x4c }, { 0x04, 0x4c }, { 0x04, 0x54 }, { 0x0b, 0x27 },
};
const Ov03Point data_02250220[WINDOW_LAYOUTS] = {
    { 0xea, 0x72 }, { 0xea, 0x72 }, { 0xf8, 0x70 }, { 0xf8, 0x70 }, { 0x64, 0x70 }, { 0xea, 0x72 },
};
const Ov03Point data_02250238[WINDOW_LAYOUTS - 1][2] = {
    { { 0x10, 0x84 }, { 0x84, 0x84 } }, { { 0x10, 0x84 }, { 0x84, 0x84 } }, { { 0x09, 0xa7 }, { 0x83, 0xa7 } },
    { { 0x09, 0xa7 }, { 0x83, 0xa7 } }, { { 0x09, 0xa7 }, { 0x83, 0xa7 } },
};
Ov03Window *data_02253B64;

void func_ov03_022461C8(Ov03Task *task, void *arg);
void func_ov03_0224627C(Ov03Task *task, void *arg);
void func_ov03_022462D8(Ov03Task *task, void *arg);
void func_ov03_02246368(Ov03Task *task, void *arg);
void func_ov03_022463B0(s32 button);
void func_ov03_02246470(Ov03Cell *cell, s32 top);
void func_ov03_022464FC(s32 y);
void func_ov03_022466B0(Ov03Task *task, void *arg);
void func_ov03_02246728(Ov03Task *task, void *arg);
void func_ov03_02246880(Ov03Task *task, void *arg);
void func_ov03_02246964(Ov03Task *task, void *arg);

/* 0x02246A40 DWCi_WINlInitEx */
void func_ov03_02246A40(s32 msgIndex, s32 layout, s32 fade, s32 slot, s32 value)
{
    u8 textEffects[WINDOW_LAYOUTS] = { 1, 1, 0, 0, 1, 1 }; /* 022501A8: whether window 1 has the colour effect */
    s32 textObjCount;
    u16 *str;
    s32 i;

    str = func_ov03_02234070(data_02253A7C, msgIndex, slot, value);
    data_02253B64 = func_ov03_0224BB24(sizeof(Ov03Window), 4);
    data_02253B64->layout = layout;
    data_02253B64->choice = -2;
    data_02253B64->fade = fade;
    sub_0200283c(&reg_G2_BLDCNT, 0x1f, 0);
    data_02253B64->frame = func_ov03_0224A950(0, data_02250198[layout], 0);
    func_ov03_0224A3CC(data_02253B64->frame, -1, 0x100, 0);
    func_ov03_0224A358(data_02253B64->frame, -1, 0);
    for (i = 0; i < data_022501A0[layout]; i++) {
        data_02253B64->buttons[i] = func_ov03_0224A950(0, data_022501D0[layout][i], 0);
        func_ov03_0224A3CC(data_02253B64->buttons[i], -1, 0x100, 0);
        func_ov03_0224A358(data_02253B64->buttons[i], -1, 0);
    }
    data_02253B64->text = func_ov03_0224B4E8(0, 0x20, 0xc, 1, &textObjCount, 0);
    data_02253B64->textCell = func_ov03_0224A6B8(0, textObjCount, 0);
    func_ov03_0224B034(data_02253B64->text, 0, 0, data_022501F0[layout].x, data_022501F0[layout].y, 2, func_ov03_0222FACC(), str);
    func_ov03_0224AF84(data_02253B64->text, 0x100, 0, data_02253B64->textCell, 0);
    func_ov03_0224B710(0, 0, 0x1f, 0);
    func_ov03_0224B710(0, 1, 0x1f, textEffects[data_02253B64->layout]);
    func_ov03_0224B710(0, 3, 0x1f, 1);
    func_ov03_0224B87C(0, 1, &data_022501B0);
    func_ov03_022464FC(0xc0);
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0xe000) | (3 << 13);
    if (fade) {
        data_02253B64->task = func_ov03_0224CD08(1, func_ov03_02246964, 0, 0x78);
    } else {
        data_02253B64->task = func_ov03_0224CD08(1, func_ov03_02246880, 0, 0x78);
    }
}

/* 0x022469F4 DWCi_WINlEnd */
void func_ov03_022469F4(void)
{
    func_ov03_0224CC54(0, data_02253B64->task);
    data_02253B64->task = func_ov03_0224CD08(1, func_ov03_02246368, 0, 0x78);
}

/* 0x022469E0 DWCi_WINlGet */
s32 func_ov03_022469E0(void)
{
    return data_02253B64->choice;
}

/* 0x022469C4 DWCi_WINlIsInit */
BOOL func_ov03_022469C4(void)
{
    return data_02253B64 != 0;
}

/* 0x02246964 taskV: darkens the screen behind the window */
void func_ov03_02246964(Ov03Task *task, void *arg)
{
    data_02253B64->brightness--;
    sub_020027f4(&reg_G2_BLDCNT, data_02253B64->brightness);
    if (data_02253B64->brightness > -12) {
        return;
    }
    func_ov03_0224CC74(task, func_ov03_02246880);
}

/* 0x02246880 taskMove: 12 pixels up a frame */
void func_ov03_02246880(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    func_ov03_0224A320(data_02253B64->frame, 0, &x, &y);
    y = y - 12;
    if (y > data_02250208[data_02253B64->layout].y) {
        func_ov03_022464FC(y);
        return;
    }
    func_ov03_022464FC(data_02250208[data_02253B64->layout].y);
    if (data_02253B64->layout == WINDOW_TIMED) {
        data_02253B64->task = func_ov03_0224CD08(0, func_ov03_022466B0, 0, 0x78);
    } else {
        data_02253B64->task = func_ov03_0224CD08(0, func_ov03_02246728, 0, 0x78);
    }
    func_ov03_0224CC54(1, task);
}

/* 0x02246728 taskMain (public code, no C of ours): a touch on a button, or A or B, chooses it */
void func_ov03_02246728(Ov03Task *task, void *arg)
{
    Ov03Rect rect;
    s32 i;

    for (i = 0; i < data_022501A0[data_02253B64->layout]; i++) {
        func_ov03_0224B6B8(&data_02250238[data_02253B64->layout][data_022501B8[data_02253B64->layout][i]],
                           &data_022501DC[data_02253B64->layout], &rect);
        if (func_ov03_0224BDF8(&rect)) {
            data_02253B64->choice = i;
            break;
        }
    }
    if (func_ov03_0224BF18(1)) {
        data_02253B64->choice = data_022501C4[data_02253B64->layout][0];
    }
    if (func_ov03_0224BF18(2)) {
        data_02253B64->choice = data_022501C4[data_02253B64->layout][1];
    }
    for (i = 0; i < data_022501A0[data_02253B64->layout]; i++) {
        if (i == data_02253B64->choice) {
            func_ov03_022463B0(i);
            return;
        }
    }
    data_02253B64->choice = -1;
}

/* 0x022466B0 taskMain1: the layout without buttons stays for 120 frames */
void func_ov03_022466B0(Ov03Task *task, void *arg)
{
    data_02253B64->choice = -1;
    data_02253B64->frames++;
    if (data_02253B64->frames < 0x78) {
        return;
    }
    func_ov03_0224CC54(0, task);
    data_02253B64->task = func_ov03_0224CD08(1, func_ov03_02246368, 0, 0x78);
}

/* 0x022464FC disp: the top of the frame goes to y, with the text, the buttons and window 0 */
void func_ov03_022464FC(s32 y)
{
    s32 i;
    s32 top;
    s32 bottom;
    Ov03Rect rect;

    func_ov03_0224A3CC(data_02253B64->frame, -1, data_02250208[data_02253B64->layout].x, y);
    func_ov03_0224A3CC(data_02253B64->textCell, -1, data_02250194.x + data_02250208[data_02253B64->layout].x, y + data_02250194.y);
    func_ov03_02246470(data_02253B64->frame, y);
    func_ov03_02246470(data_02253B64->textCell, y);
    for (i = 0; i < data_022501A0[data_02253B64->layout]; i++) {
        func_ov03_0224A3CC(data_02253B64->buttons[i], -1, data_02250238[data_02253B64->layout][data_022501B8[data_02253B64->layout][i]].x,
                           y + data_02250238[data_02253B64->layout][data_022501B8[data_02253B64->layout][i]].y -
                               data_02250208[data_02253B64->layout].y);
        func_ov03_02246470(data_02253B64->buttons[i], y);
    }
    top = y & 0xff;
    if (top >= 0xc0) {
        bottom = 0;
        top = 0;
    } else {
        bottom = top + data_02250220[data_02253B64->layout].y;
    }
    if (bottom > 0xc0) {
        bottom = 0xc0;
    }
    func_ov03_0224B6EC(data_02250208[data_02253B64->layout].x, top,
                       data_02250208[data_02253B64->layout].x + data_02250220[data_02253B64->layout].x, bottom, &rect);
    func_ov03_0224B87C(0, 0, &rect);
}

/* 0x02246470 dispCell: hides the sprites above top or below the screen */
void func_ov03_02246470(Ov03Cell *cell, s32 top)
{
    s32 x;
    s32 y;
    s32 count;
    s32 i;
    s32 effect;

    count = func_ov03_0224A618(cell);
    for (i = 0; i < count; i++) {
        func_ov03_0224A320(cell, i, &x, &y);
        if (y >= top && y < 0xc0) {
            effect = 0;
        } else {
            effect = 0x200;
        }
        func_ov03_0224A560(cell, i, effect, 0);
    }
}

/* 0x022463B0 pushButton: lights the button chosen */
void func_ov03_022463B0(s32 button)
{
    func_ov03_0224A9D0(0, data_022501D0[data_02253B64->layout][button] + 1, func_ov03_0224A620(data_02253B64->buttons[button], 0));
    func_ov03_0224A3CC(data_02253B64->buttons[button], -1,
                       data_02250238[data_02253B64->layout][data_022501B8[data_02253B64->layout][button]].x,
                       data_02250238[data_02253B64->layout][data_022501B8[data_02253B64->layout][button]].y);
    func_ov03_0224A358(data_02253B64->buttons[button], -1, 0);
}

/* 0x02246368 taskEnd */
void func_ov03_02246368(Ov03Task *task, void *arg)
{
    data_02253B64->delay++;
    if (data_02253B64->delay < 8) {
        return;
    }
    func_ov03_0224CC74(task, func_ov03_022462D8);
}

/* 0x022462D8 taskEnd1: 12 pixels down a frame */
void func_ov03_022462D8(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    func_ov03_0224A320(data_02253B64->frame, 0, &x, &y);
    y = y + 12;
    func_ov03_022464FC(y);
    if (y < 0xc0) {
        return;
    }
    if (data_02253B64->fade != 0) {
        func_ov03_0224CC74(task, func_ov03_0224627C);
        return;
    }
    func_ov03_0224CC74(task, func_ov03_022461C8);
}

/* 0x0224627C taskEnd2: the screen gets bright again */
void func_ov03_0224627C(Ov03Task *task, void *arg)
{
    data_02253B64->brightness++;
    sub_020027f4(&reg_G2_BLDCNT, data_02253B64->brightness);
    if (data_02253B64->brightness < 0) {
        return;
    }
    func_ov03_0224CC74(task, func_ov03_022461C8);
}

/* 0x022461C8 taskEnd3 */
void func_ov03_022461C8(Ov03Task *task, void *arg)
{
    s32 i;

    reg_GX_DISPCNT = reg_GX_DISPCNT & ~0xe000;
    func_ov03_0224A62C(data_02253B64->frame);
    func_ov03_0224A62C(data_02253B64->textCell);
    for (i = 0; i < data_022501A0[data_02253B64->layout]; i++) {
        if (data_02253B64->buttons[i] != 0) {
            func_ov03_0224A62C(data_02253B64->buttons[i]);
        }
    }
    func_ov03_0224B4BC(data_02253B64->text);
    func_ov03_0224CC54(1, task);
    func_ov03_0224BAD4(&data_02253B64);
}
