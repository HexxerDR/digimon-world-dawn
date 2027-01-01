/* button.c (ov03, 0x0222F2D0): the row of buttons at the bottom of the Wi-Fi setup screen (button.c of Nintendo's DWC utility). Our own C.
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

void taskRelease(Ov03Task *task, void *arg);
void button_taskEnd1(Ov03Task *task, void *arg);
void button_taskEnd(Ov03Task *task, void *arg);
void button_taskMain(Ov03Task *task, void *arg);
void button_taskStart1(Ov03Task *task, void *arg);
void taskStart(Ov03Task *task, void *arg);
void button_disp(s32 y);

/* per variant: the number of buttons, the cell and the position of each */
/* 0x0224F7AC */
const u8 button_CELL_BUTTON[7][2] = {
    { 0x27, 0x1f }, { 0x25, 0 }, { 0x27, 0 }, { 0x23, 0x1d }, { 0x21, 0 }, { 0x59, 0 }, { 0x27, 0x21 },
};
/* 0x0224F7BC */
const u8 button_POS_TBL[7][2] = { { 0, 1 }, { 0, 0 }, { 0, 0 }, { 0, 1 }, { 1, 0 }, { 1, 0 }, { 0, 1 } };
/* 0x0224F7A4 */
const Ov03Point button_C_BUTTON[2] = { { 8, 172 }, { 132, 172 } };
/* 0x0224F79C */
const u8 button_BUTTON_NUM[7] = { 2, 1, 1, 2, 1, 1, 2 };
/* 0x0224F798 */
const Ov03Point button_S_BUTTON = { 120, 16 }; /* the size of a button */
/* 0x0224F794 */
const Ov03Point C_BUTTON_BACK = { 0, 168 }; /* the bar when the row is in place */
/* 0x022539E8 */
Ov03Button *MemBtn;

/* 0x0222F89C DWCi_BTNlInit */
void DWCi_BTNlInit(s32 variant)
{
    s32 count = button_BUTTON_NUM[variant];
    s32 i;

    MemBtn = DWCi_HEAPlAllocEx(sizeof(Ov03Button), 4);
    MemBtn->state = -2;
    MemBtn->variant = variant;
    for (i = 0; i < count; i++) {
        MemBtn->objects[i] = DWCi_CEINlSetExCell(0, button_CELL_BUTTON[variant][i], 1);
        DWCi_CELLlSetPriority(MemBtn->objects[i], -1, 1);
    }
    MemBtn->objects[2] = DWCi_CEINlSetExCell(0, 1, 1);
    DWCi_CELLlSetPriority(MemBtn->objects[2], -1, 1);
    button_disp(192);
    MemBtn->task = DWCi_TSKlForm(0, taskStart, 0, 120);
}

/* 0x0222F86C DWCi_BTNlEnd */
void DWCi_BTNlEnd(void)
{
    MemBtn->exiting = TRUE;
    DWCi_TSKlChangeFunc(MemBtn->task, button_taskEnd);
}

/* 0x0222F858 DWCi_BTNlGet */
s32 DWCi_BTNlGet(void)
{
    return MemBtn->state;
}

/* 0x0222F838 DWCi_BTNlSet */
void DWCi_BTNlSet(s32 state)
{
    if (MemBtn->state == -1) {
        MemBtn->state = state;
    }
}

/* 0x0222F824 DWCi_BTNlSetForce */
void DWCi_BTNlSetForce(s32 state)
{
    MemBtn->state = state;
}

/* 0x0222F7F8 DWCi_BTNlIsEnd */
BOOL DWCi_BTNlIsEnd(void)
{
    if (MemBtn == 0) {
        return TRUE;
    }
    return MemBtn->exiting == FALSE;
}

/* 0x0222F7E0 DWCi_BTNlEnable */
void DWCi_BTNlEnable(void)
{
    MemBtn->locked = FALSE;
}

/* 0x0222F7C8 DWCi_BTNlDisable */
void DWCi_BTNlDisable(void)
{
    MemBtn->locked = TRUE;
}

/* 0x0222F71C disp: y is the place of the bar */
void button_disp(s32 y)
{
    s32 count = button_BUTTON_NUM[MemBtn->variant];
    s32 buttonY = y + button_C_BUTTON[0].y - C_BUTTON_BACK.y;
    s32 i;

    DWCi_CELLlSetPosition(MemBtn->objects[2], -1, C_BUTTON_BACK.x, y);
    for (i = 0; i < count; i++) {
        DWCi_CELLlSetPosition(MemBtn->objects[i], -1, button_C_BUTTON[button_POS_TBL[MemBtn->variant][i]].x, buttonY);
    }
}

/* 0x0222F6A8 taskStart */
void taskStart(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    DWCi_CELLlGetPosition(MemBtn->objects[2], 0, &x, &y);
    y -= 4;
    button_disp(y);
    if (y <= C_BUTTON_BACK.y) {
        button_disp(C_BUTTON_BACK.y);
        DWCi_TSKlChangeFunc(task, button_taskStart1);
    }
}

/* 0x0222F64C taskStart1 */
void button_taskStart1(Ov03Task *task, void *arg)
{
    MemBtn->state = -1;
    MemBtn->counter++;
    if (MemBtn->counter >= 4) {
        MemBtn->counter = 0;
        DWCi_TSKlChangeFunc(task, button_taskMain);
    }
}

/* 0x0222F4BC taskMain */
void button_taskMain(Ov03Task *task, void *arg)
{
    s32 count = button_BUTTON_NUM[MemBtn->variant];
    s32 i;
    Ov03Rect rect;
    s32 cell;

    if (!MemBtn->locked) {
        if (MemBtn->state != -1) {
            return;
        }
        for (i = 0; i < count; i++) {
            DWCi_Coord2Rect(&button_C_BUTTON[button_POS_TBL[MemBtn->variant][i]], &button_S_BUTTON, &rect);
            if (!DWCi_TPlCheckTrigger(&rect)) {
                continue;
            }
            if (MemBtn->selectTask != 0) {
                break;
            }
            cell = button_CELL_BUTTON[MemBtn->variant][i] + 1;
            DWCi_CEINlSet(0, cell, DWCi_CELLlGetObj(MemBtn->objects[i], 0));
            DWCi_CELLlSetPosition(MemBtn->objects[i], -1, button_C_BUTTON[button_POS_TBL[MemBtn->variant][i]].x,
                               button_C_BUTTON[button_POS_TBL[MemBtn->variant][i]].y);
            DWCi_CELLlSetPriority(MemBtn->objects[i], -1, 1);
            MemBtn->selectTask = DWCi_TSKlForm(0, taskRelease, 0, 110);
            MemBtn->state = i;
            return;
        }
    }
    MemBtn->state = -1;
}

/* 0x0222F458 taskEnd */
void button_taskEnd(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    DWCi_CELLlGetPosition(MemBtn->objects[2], 0, &x, &y);
    y += 4;
    button_disp(y);
    if (y >= 192) {
        DWCi_TSKlChangeFunc(task, button_taskEnd1);
    }
}

/* 0x0222F3DC taskEnd1 */
void button_taskEnd1(Ov03Task *task, void *arg)
{
    s32 i;

    DWCi_TSKlDelete(0, task);
    if (MemBtn->selectTask != 0) {
        DWCi_TSKlDelete(0, MemBtn->selectTask);
    }
    for (i = 0; i < 2; i++) {
        if (MemBtn->objects[i] != 0) {
            DWCi_CELLlDelete(MemBtn->objects[i]);
        }
    }
    DWCi_CELLlDelete(MemBtn->objects[2]);
    DWCi_HEAPlFree_(&MemBtn);
}

/* 0x0222F2D0 taskRelease: 16 frames after the touch the buttons get their normal cells back */
void taskRelease(Ov03Task *task, void *arg)
{
    s32 count;
    s32 i;
    s32 cell;

    MemBtn->counter++;
    if (MemBtn->counter < 16) {
        return;
    }
    count = button_BUTTON_NUM[MemBtn->variant];
    for (i = 0; i < count; i++) {
        cell = button_CELL_BUTTON[MemBtn->variant][i];
        DWCi_CEINlSet(0, cell, DWCi_CELLlGetObj(MemBtn->objects[i], 0));
        DWCi_CELLlSetPriority(MemBtn->objects[i], -1, 1);
    }
    button_disp(C_BUTTON_BACK.y);
    MemBtn->counter = 0;
    MemBtn->state = -1;
    if (MemBtn->selectTask != 0) {
        MemBtn->selectTask = 0;
        DWCi_TSKlDelete(0, task);
    }
}
