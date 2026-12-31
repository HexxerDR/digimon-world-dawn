/* ov03_0222f2d0: the row of buttons at the bottom of the Wi-Fi setup screen (button.c of Nintendo's DWC utility). Our own C.
 * The row slides in from below, takes a touch and slides out again; objects[2] is the bar behind the buttons.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "ov03_util.h"

typedef struct {
    Ov03Cell *objects[3];
    Ov03Task *task;
    Ov03Task *selectTask;
    u16 counter;
    s8 state; /* -2 sliding in, -1 none, else the button pressed */
    u8 variant;
    u8 locked;
    u8 exiting;
} Ov03Button;

void func_ov03_0222F2D0(Ov03Task *task, void *arg);
void func_ov03_0222F3DC(Ov03Task *task, void *arg);
void func_ov03_0222F458(Ov03Task *task, void *arg);
void func_ov03_0222F4BC(Ov03Task *task, void *arg);
void func_ov03_0222F64C(Ov03Task *task, void *arg);
void func_ov03_0222F6A8(Ov03Task *task, void *arg);
void func_ov03_0222F71C(s32 y);

/* per variant: the number of buttons, the cell and the position of each */
const u8 data_0224F7AC[7][2] = {
    { 0x27, 0x1f }, { 0x25, 0 }, { 0x27, 0 }, { 0x23, 0x1d }, { 0x21, 0 }, { 0x59, 0 }, { 0x27, 0x21 },
};
const u8 data_0224F7BC[7][2] = { { 0, 1 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 1, 0 }, { 1, 0 }, { 0, 1 } };
const Ov03Point data_0224F7A4[2] = { { 8, 172 }, { 132, 172 } };
const u8 data_0224F79C[7] = { 2, 1, 1, 2, 1, 1, 2 };
const Ov03Point data_0224F798 = { 120, 16 }; /* the size of a button */
const Ov03Point data_0224F794 = { 0, 168 }; /* the bar when the row is in place */
Ov03Button *data_022539E8;

/* 0x0222F89C DWCi_BTNlInit */
void func_ov03_0222F89C(s32 variant)
{
    s32 count = data_0224F79C[variant];
    s32 i;

    data_022539E8 = func_ov03_0224BB24(sizeof(Ov03Button), 4);
    data_022539E8->state = -2;
    data_022539E8->variant = variant;
    for (i = 0; i < count; i++) {
        data_022539E8->objects[i] = func_ov03_0224A950(0, data_0224F7AC[variant][i], 1);
        func_ov03_0224A358(data_022539E8->objects[i], -1, 1);
    }
    data_022539E8->objects[2] = func_ov03_0224A950(0, 1, 1);
    func_ov03_0224A358(data_022539E8->objects[2], -1, 1);
    func_ov03_0222F71C(192);
    data_022539E8->task = func_ov03_0224CD08(0, func_ov03_0222F6A8, 0, 120);
}

/* 0x0222F86C DWCi_BTNlEnd */
void func_ov03_0222F86C(void)
{
    data_022539E8->exiting = TRUE;
    func_ov03_0224CC74(data_022539E8->task, func_ov03_0222F458);
}

/* 0x0222F858 DWCi_BTNlGet */
s32 func_ov03_0222F858(void)
{
    return data_022539E8->state;
}

/* 0x0222F838 DWCi_BTNlSet */
void func_ov03_0222F838(s32 state)
{
    if (data_022539E8->state == -1) {
        data_022539E8->state = state;
    }
}

/* 0x0222F824 DWCi_BTNlSetForce */
void func_ov03_0222F824(s32 state)
{
    data_022539E8->state = state;
}

/* 0x0222F7F8 DWCi_BTNlIsEnd */
BOOL func_ov03_0222F7F8(void)
{
    if (data_022539E8 == 0) {
        return TRUE;
    }
    return data_022539E8->exiting == FALSE;
}

/* 0x0222F7E0 DWCi_BTNlEnable */
void func_ov03_0222F7E0(void)
{
    data_022539E8->locked = FALSE;
}

/* 0x0222F7C8 DWCi_BTNlDisable */
void func_ov03_0222F7C8(void)
{
    data_022539E8->locked = TRUE;
}

/* 0x0222F71C disp: y is the place of the bar */
void func_ov03_0222F71C(s32 y)
{
    s32 count = data_0224F79C[data_022539E8->variant];
    s32 buttonY = y + data_0224F7A4[0].y - data_0224F794.y;
    s32 i;

    func_ov03_0224A3CC(data_022539E8->objects[2], -1, data_0224F794.x, y);
    for (i = 0; i < count; i++) {
        func_ov03_0224A3CC(data_022539E8->objects[i], -1, data_0224F7A4[data_0224F7BC[data_022539E8->variant][i]].x, buttonY);
    }
}

/* 0x0222F6A8 taskStart */
void func_ov03_0222F6A8(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    func_ov03_0224A320(data_022539E8->objects[2], 0, &x, &y);
    y -= 4;
    func_ov03_0222F71C(y);
    if (y <= data_0224F794.y) {
        func_ov03_0222F71C(data_0224F794.y);
        func_ov03_0224CC74(task, func_ov03_0222F64C);
    }
}

/* 0x0222F64C taskStart1 */
void func_ov03_0222F64C(Ov03Task *task, void *arg)
{
    data_022539E8->state = -1;
    data_022539E8->counter++;
    if (data_022539E8->counter >= 4) {
        data_022539E8->counter = 0;
        func_ov03_0224CC74(task, func_ov03_0222F4BC);
    }
}

/* 0x0222F4BC taskMain */
void func_ov03_0222F4BC(Ov03Task *task, void *arg)
{
    s32 count = data_0224F79C[data_022539E8->variant];
    s32 i;
    Ov03Rect rect;
    s32 cell;

    if (!data_022539E8->locked) {
        if (data_022539E8->state != -1) {
            return;
        }
        for (i = 0; i < count; i++) {
            func_ov03_0224B6B8(&data_0224F7A4[data_0224F7BC[data_022539E8->variant][i]], &data_0224F798, &rect);
            if (!func_ov03_0224BDF8(&rect)) {
                continue;
            }
            if (data_022539E8->selectTask != 0) {
                break;
            }
            cell = data_0224F7AC[data_022539E8->variant][i] + 1;
            func_ov03_0224A9D0(0, cell, func_ov03_0224A620(data_022539E8->objects[i], 0));
            func_ov03_0224A3CC(data_022539E8->objects[i], -1, data_0224F7A4[data_0224F7BC[data_022539E8->variant][i]].x,
                               data_0224F7A4[data_0224F7BC[data_022539E8->variant][i]].y);
            func_ov03_0224A358(data_022539E8->objects[i], -1, 1);
            data_022539E8->selectTask = func_ov03_0224CD08(0, func_ov03_0222F2D0, 0, 110);
            data_022539E8->state = i;
            return;
        }
    }
    data_022539E8->state = -1;
}

/* 0x0222F458 taskEnd */
void func_ov03_0222F458(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    func_ov03_0224A320(data_022539E8->objects[2], 0, &x, &y);
    y += 4;
    func_ov03_0222F71C(y);
    if (y >= 192) {
        func_ov03_0224CC74(task, func_ov03_0222F3DC);
    }
}

/* 0x0222F3DC taskEnd1 */
void func_ov03_0222F3DC(Ov03Task *task, void *arg)
{
    s32 i;

    func_ov03_0224CC54(0, task);
    if (data_022539E8->selectTask != 0) {
        func_ov03_0224CC54(0, data_022539E8->selectTask);
    }
    for (i = 0; i < 2; i++) {
        if (data_022539E8->objects[i] != 0) {
            func_ov03_0224A62C(data_022539E8->objects[i]);
        }
    }
    func_ov03_0224A62C(data_022539E8->objects[2]);
    func_ov03_0224BAD4(&data_022539E8);
}

/* 0x0222F2D0 taskRelease: 16 frames after the touch the buttons get their normal cells back */
void func_ov03_0222F2D0(Ov03Task *task, void *arg)
{
    s32 count;
    s32 i;
    s32 cell;

    data_022539E8->counter++;
    if (data_022539E8->counter < 16) {
        return;
    }
    count = data_0224F79C[data_022539E8->variant];
    for (i = 0; i < count; i++) {
        cell = data_0224F7AC[data_022539E8->variant][i];
        func_ov03_0224A9D0(0, cell, func_ov03_0224A620(data_022539E8->objects[i], 0));
        func_ov03_0224A358(data_022539E8->objects[i], -1, 1);
    }
    func_ov03_0222F71C(data_0224F794.y);
    data_022539E8->counter = 0;
    data_022539E8->state = -1;
    if (data_022539E8->selectTask != 0) {
        data_022539E8->selectTask = 0;
        func_ov03_0224CC54(0, task);
    }
}
