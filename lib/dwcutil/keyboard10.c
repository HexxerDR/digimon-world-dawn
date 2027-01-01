/* keyboard10.c (ov03, 0x02232150): the number pad of the Wi-Fi setup screen (keyboard10.c of Nintendo's DWC utility). Our own C, but for three functions:
 * Public code: pokebw2, lib/dwcutilui/src/keyboard10.c for 0x02232944, 0x02232D40 and 0x02232F10, with our names.
 * Ten digit keys, two arrow keys and two buttons under them, used by touch or with the pad; the rows slide up into place one after
 * the other and back down again. One numbering: the digits 0 to 9, the arrows 10 and 11, the buttons 12 and 13.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "ov03_util.h"

#define DIGIT_KEYS 10
#define FIRST_ARROW DIGIT_KEYS
#define FIRST_BUTTON (FIRST_ARROW + 2)

/* codes of keys that are no digits */
#define KEY_NONE 0
#define KEY_LEFT 0x10
#define KEY_RIGHT 0x11
#define KEY_CANCEL 0x12
#define KEY_CONFIRM 0x13
#define KEY_IDLE 0x1f

typedef struct {
    Ov03Text *rows[4]; /* 0x00: the labels of each row */
    Ov03Oam *keyOams[DIGIT_KEYS]; /* 0x10 */
    Ov03Oam *arrowOams[2]; /* 0x38 */
    Ov03Cell *buttons[2]; /* 0x40 */
    Ov03Cell *rowCells[4]; /* 0x48: the sprites that show the labels */
    Ov03Cell *cursor; /* 0x58 */
    Ov03Task *task; /* 0x5c */
    u8 code; /* 0x60: the code of the key entered in this frame */
    s8 touched; /* 0x61: the key the touch started on */
    s8 pressed; /* 0x62: the key drawn as pressed */
    s8 cursorPos; /* 0x63 */
    s8 lastPos; /* 0x64: the key the cursor came from */
    u8 repeat; /* 0x65: how long the left arrow has been held */
    u8 leftEnabled; /* 0x66 */
    u8 digitsEnabled; /* 0x67 */
    u8 rightEnabled; /* 0x68 */
    u8 buzzed; /* 0x69: the error sound of a B press has played */
} Ov03NumberPad;

void keyboard10_taskEnd5(Ov03Task *task, void *arg);
void keyboard10_taskEnd4(Ov03Task *task, void *arg);
void keyboard10_taskEnd3(Ov03Task *task, void *arg);
void keyboard10_taskEnd2(Ov03Task *task, void *arg);
void keyboard10_taskEnd1(Ov03Task *task, void *arg);
void keyboard10_taskEnd0(Ov03Task *task, void *arg);
void keyboard10_moveFocus(s32 direction);
void keyboard10_dispFocus(void);
void keyboard10_changeColor(s32 key, s32 pressed);
void keyboard10_disp(s32 row, s32 y);
void keyboard10_key(void);
void keyboard10_exchangeBack(s32 key);
void keyboard10_touch(void);
void keyboard10_touchRelease(void);
void keyboard10_touchTriger(void);
void keyboard10_taskMain(Ov03Task *task, void *arg);
void keyboard10_taskStart4(Ov03Task *task, void *arg);
void keyboard10_taskStart3(Ov03Task *task, void *arg);
void keyboard10_taskStart2(Ov03Task *task, void *arg);
void keyboard10_taskStart1(Ov03Task *task, void *arg);
void keyboard10_taskStart0(Ov03Task *task, void *arg);

/* The order of the tables is that of the public version; it gives the ROM's layout. */
/* 0x0224FAFC */
const u8 keyboard10_CL_BTN[2] = { 4, 5 }; /* the palettes of a button, normal and pressed */
/* 0x0224FB04 */
const u8 keyboard10_CN_BTN[2] = { 0x3c, 0x3d }; /* the cells of the buttons */
/* 0x0224FB08 */
const u8 keyboard10_CL_KEY[2] = { 2, 3 }; /* the palettes of a key */
/* 0x0224FB00 */
const u8 keyboard10_CN_SKEY[2] = { 0x37, 0x38 }; /* the cells of the arrows */
/* 0x0224FB10 */
const u8 keyboard10_SKEY_OUT[3] = { KEY_LEFT, KEY_RIGHT, KEY_NONE }; /* the codes of the arrows */
/* 0x0224FB1C */
const Ov03Point keyboard10_S_SKEY = { 28, 20 }; /* the size of an arrow */
/* 0x0224FB20 */
const Ov03Point keyboard10_S_BTN = { 120, 18 }; /* the size of a button */
/* 0x0224FB18 */
const Ov03Point keyboard10_S_CANV = { 12, 4 }; /* the size of a row's labels in characters */
/* 0x0224FB14 */
const Ov03Point keyboard10_S_KEY = { 28, 20 }; /* the size of a digit key */
/* 0x0224FB44 */
const Ov03Point keyboard10_C_SKEY[2] = { { 114, 145 }, { 146, 145 } }; /* the arrows */
/* 0x0224FB4C */
const Ov03Point keyboard10_C_BTN[2] = { { 4, 170 }, { 132, 170 } }; /* the buttons */
/* 0x0224FB54 */
const u8 keyboard10_KEY_OUT[12] = { '7', '8', '9', '4', '5', '6', '1', '2', '3', '0' }; /* the codes of the digits */
/* 0x0224FB60 */
const u16 keyboard10_KEY_CHR[13] = { '7', '8', '9', '4', '5', '6', '1', '2', '3', '0', ' ', ' ' }; /* the labels */
/* 0x0224FB7C */
const Ov03Point keyboard10_C_KEY[DIGIT_KEYS] = {
    { 82, 76 }, { 114, 76 }, { 146, 76 }, { 82, 99 }, { 114, 99 }, { 146, 99 }, { 82, 122 }, { 114, 122 }, { 146, 122 }, { 82, 145 },
};
/* the places of the cursor on each key */
/* 0x0224FBA4 */
const Ov03Point keyboard10_C_FOCUS[FIRST_BUTTON + 2] = {
    { 80, 74 },   { 112, 74 },  { 144, 74 }, { 80, 97 },   { 112, 97 },  { 144, 97 }, { 80, 120 },
    { 112, 120 }, { 144, 120 }, { 80, 143 }, { 112, 143 }, { 144, 143 }, { 2, 168 },  { 130, 168 },
};
/* 0x02253A40 */
Ov03NumberPad *MemKb10;

/* 0x022334A8 DWCi_KB10lInit */
void DWCi_KB10lInit(void)
{
    u16 rect[4] = { 0, 1, 0, 0 };
    s32 objCount;
    u16 label[2];
    s32 i;
    s32 k;
    s32 j;

    rect[2] = keyboard10_S_KEY.x;
    rect[3] = keyboard10_S_KEY.y;
    MemKb10 = DWCi_HEAPlAllocEx(sizeof(Ov03NumberPad), 4);
    MemKb10->code = KEY_IDLE;
    MemKb10->cursorPos = 0;
    MemKb10->leftEnabled = TRUE;
    MemKb10->digitsEnabled = TRUE;
    MemKb10->rightEnabled = TRUE;
    for (i = 0; i < DIGIT_KEYS; i++) {
        MemKb10->keyOams[i] = DWCi_CEINlSetExObj(0, 0x36);
        Ov03SetObjEffect(MemKb10->keyOams[i], 0x200, 0);
        Ov03SetObjPriority(MemKb10->keyOams[i], 3);
    }
    for (i = 0; i < 2; i++) {
        MemKb10->arrowOams[i] = DWCi_CEINlSetExObj(0, keyboard10_CN_SKEY[i]);
        Ov03SetObjEffect(MemKb10->arrowOams[i], 0x200, 0);
        Ov03SetObjPriority(MemKb10->arrowOams[i], 3);
    }
    for (i = 0; i < 2; i++) {
        MemKb10->buttons[i] = DWCi_CEINlSetExCell(0, keyboard10_CN_BTN[i], 1);
        DWCi_CELLlSetEffect(MemKb10->buttons[i], -1, 0x200, 0);
        DWCi_CELLlSetPriority(MemKb10->buttons[i], -1, 3);
    }
    label[1] = 0;
    for (i = 0; i < 4; i++) {
        MemKb10->rows[i] = DWCi_FNTlFormEx(0, keyboard10_S_CANV.x, keyboard10_S_CANV.y, 0, &objCount, 0);
        k = i * 3;
        rect[0] = 0;
        for (j = 0; j < 3; j++, k++, rect[0] += 32) {
            label[0] = keyboard10_KEY_CHR[k];
            DWCi_FNTlDrawRect(MemKb10->rows[i], rect[0], rect[1], rect[2], rect[3], 2, 0x480, label);
        }
        MemKb10->rowCells[i] = DWCi_CELLlForm(0, objCount, 0);
    }
    MemKb10->cursor = DWCi_CEINlSetExCell(0, 0x44, 1);
    DWCi_CELLlSetEffect(MemKb10->cursor, -1, 0x200, 0);
    DWCi_CELLlSetPriority(MemKb10->cursor, -1, 2);
    MemKb10->task = DWCi_TSKlForm(0, keyboard10_taskStart0, 0, 120);
    keyboard10_disp(0, 192);
}

/* 0x0223346C DWCi_KB10lEnd */
void DWCi_KB10lEnd(void)
{
    DWCi_CELLlDelete(MemKb10->cursor);
    DWCi_TSKlChangeFunc(MemKb10->task, keyboard10_taskEnd0);
}

/* 0x02233458 DWCi_KB10lGet */
u8 DWCi_KB10lGet(void)
{
    return MemKb10->code;
}

/* 0x02233444 DWCi_KB10lSetErase */
void DWCi_KB10lSetErase(u8 enabled)
{
    MemKb10->leftEnabled = enabled;
}

/* 0x02233430 DWCi_KB10lSetInput */
void DWCi_KB10lSetInput(u8 enabled)
{
    MemKb10->digitsEnabled = enabled;
}

/* 0x0223341C DWCi_KB10lSetShift */
void DWCi_KB10lSetShift(u8 enabled)
{
    MemKb10->rightEnabled = enabled;
}

/* 0x02233400 DWCi_KB10lIsInit */
BOOL DWCi_KB10lIsInit(void)
{
    return MemKb10 != 0;
}

/* 0x02233364 taskStart0: the first row slides in */
void keyboard10_taskStart0(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    Ov03GetObjPosition(MemKb10->keyOams[0], (u32 *)&x, (u32 *)&y);
    y -= 12;
    if (y > keyboard10_C_KEY[0].y) {
        keyboard10_disp(0, y);
        return;
    }
    keyboard10_disp(0, keyboard10_C_KEY[0].y);
    keyboard10_disp(1, 192);
    DWCi_TSKlChangeFunc(task, keyboard10_taskStart1);
}

/* 0x022332C8 taskStart1 */
void keyboard10_taskStart1(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    Ov03GetObjPosition(MemKb10->keyOams[3], (u32 *)&x, (u32 *)&y);
    y -= 12;
    if (y > keyboard10_C_KEY[3].y) {
        keyboard10_disp(1, y);
        return;
    }
    keyboard10_disp(1, keyboard10_C_KEY[3].y);
    keyboard10_disp(2, 192);
    DWCi_TSKlChangeFunc(task, keyboard10_taskStart2);
}

/* 0x0223322C taskStart2 */
void keyboard10_taskStart2(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    Ov03GetObjPosition(MemKb10->keyOams[6], (u32 *)&x, (u32 *)&y);
    y -= 12;
    if (y > keyboard10_C_KEY[6].y) {
        keyboard10_disp(2, y);
        return;
    }
    keyboard10_disp(2, keyboard10_C_KEY[6].y);
    keyboard10_disp(3, 192);
    DWCi_TSKlChangeFunc(task, keyboard10_taskStart3);
}

/* 0x02233190 taskStart3 */
void keyboard10_taskStart3(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    Ov03GetObjPosition(MemKb10->keyOams[9], (u32 *)&x, (u32 *)&y);
    y -= 12;
    if (y > keyboard10_C_KEY[9].y) {
        keyboard10_disp(3, y);
        return;
    }
    keyboard10_disp(3, keyboard10_C_KEY[9].y);
    keyboard10_disp(4, 192);
    DWCi_TSKlChangeFunc(task, keyboard10_taskStart4);
}

/* 0x0223310C taskStart4: the two buttons */
void keyboard10_taskStart4(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    DWCi_CELLlGetPosition(MemKb10->buttons[0], 0, &x, &y);
    y -= 12;
    if (y > keyboard10_C_BTN[0].y) {
        keyboard10_disp(4, y);
        return;
    }
    keyboard10_disp(4, keyboard10_C_BTN[0].y);
    keyboard10_dispFocus();
    DWCi_TSKlChangeFunc(task, keyboard10_taskMain);
}

/* 0x022330EC taskMain */
void keyboard10_taskMain(Ov03Task *task, void *arg)
{
    keyboard10_touchTriger();
    keyboard10_touchRelease();
    keyboard10_touch();
    keyboard10_key();
}

/* 0x02232F10 touchTriger: the key on which a touch starts (public code) */
void keyboard10_touchTriger(void)
{
    Ov03Rect rect;
    s32 i;

    if (DWCi_TPlCheckTrigger(&DWCi_R_SCR)) {
        MemKb10->touched = -1;
        for (i = 0; i < DIGIT_KEYS; i++) {
            DWCi_Coord2Rect(&keyboard10_C_KEY[i], &keyboard10_S_KEY, &rect);
            if (DWCi_TPlCheckTrigger(&rect)) {
                if (!MemKb10->digitsEnabled) {
                    DWCi_SNDlPlay(9);
                    return;
                }
                DWCi_SNDlPlay(0);
                MemKb10->touched = i;
                return;
            }
        }
        for (i = 0; i < 2; i++) {
            DWCi_Coord2Rect(&keyboard10_C_SKEY[i], &keyboard10_S_SKEY, &rect);
            if (DWCi_TPlCheckTrigger(&rect)) {
                if ((i == 0 && !MemKb10->leftEnabled) || (i == 1 && !MemKb10->rightEnabled)) {
                    DWCi_SNDlPlay(9);
                    return;
                }
                DWCi_SNDlPlay(0);
                MemKb10->touched = i + FIRST_ARROW;
                return;
            }
        }
        for (i = 0; i < 2; i++) {
            DWCi_Coord2Rect(&keyboard10_C_BTN[i], &keyboard10_S_BTN, &rect);
            if (DWCi_TPlCheckTrigger(&rect)) {
                DWCi_SNDlPlay(0);
                MemKb10->touched = i + FIRST_BUTTON;
                return;
            }
        }
    }
}

/* the codes of the buttons; the table stands here, as in the public version, because the compiler lists it behind the one of Init */
/* 0x0224FB0C */
const u8 keyboard10_BTN_OUT[3] = { KEY_CANCEL, KEY_CONFIRM, KEY_NONE };

/* 0x02232D40 touchRelease: a key counts when the touch ends where it started (public code) */
void keyboard10_touchRelease(void)
{
    Ov03Rect rect;
    s32 i;

    MemKb10->code = KEY_NONE;
    if (DWCi_TPlCheckRelease(&DWCi_R_SCR)) {
        for (i = 0; i < DIGIT_KEYS; i++) {
            DWCi_Coord2Rect(&keyboard10_C_KEY[i], &keyboard10_S_KEY, &rect);
            if (DWCi_TPlCheckRelease(&rect)) {
                if (MemKb10->touched != i) {
                    return;
                }
                MemKb10->code = keyboard10_KEY_OUT[i];
                MemKb10->cursorPos = i;
                keyboard10_dispFocus();
                return;
            }
        }
        for (i = 0; i < 2; i++) {
            DWCi_Coord2Rect(&keyboard10_C_SKEY[i], &keyboard10_S_SKEY, &rect);
            if (DWCi_TPlCheckRelease(&rect)) {
                if (MemKb10->touched != i + FIRST_ARROW) {
                    return;
                }
                MemKb10->code = keyboard10_SKEY_OUT[i];
                MemKb10->cursorPos = i + FIRST_ARROW;
                keyboard10_dispFocus();
                return;
            }
        }
        for (i = 0; i < 2; i++) {
            DWCi_Coord2Rect(&keyboard10_C_BTN[i], &keyboard10_S_BTN, &rect);
            if (DWCi_TPlCheckRelease(&rect)) {
                if (MemKb10->touched != i + FIRST_BUTTON) {
                    return;
                }
                MemKb10->code = keyboard10_BTN_OUT[i];
                MemKb10->cursorPos = i + FIRST_BUTTON;
                keyboard10_dispFocus();
                return;
            }
        }
    }
}

/* 0x02232B50 touch: draws the key under the pen as pressed; the left arrow repeats while it is held */
void keyboard10_touch(void)
{
    Ov03Rect rect;
    s32 i;

    if (!DWCi_TPlCheck(&DWCi_R_SCR)) {
        goto release;
    }
    for (i = 0; i < DIGIT_KEYS; i++) {
        DWCi_Coord2Rect(&keyboard10_C_KEY[i], &keyboard10_S_KEY, &rect);
        if (DWCi_TPlCheck(&rect)) {
            if (MemKb10->touched != i) {
                goto release;
            }
            keyboard10_exchangeBack(i);
            goto clear;
        }
    }
    for (i = 0; i < 2; i++) {
        DWCi_Coord2Rect(&keyboard10_C_SKEY[i], &keyboard10_S_SKEY, &rect);
        if (DWCi_TPlCheck(&rect)) {
            if (MemKb10->touched != i + FIRST_ARROW) {
                goto release;
            }
            keyboard10_exchangeBack(i + FIRST_ARROW);
            if (i != 0) {
                goto clear;
            }
            MemKb10->repeat++;
            if (MemKb10->repeat < 40) {
                return;
            }
            if (!MemKb10->leftEnabled) {
                DWCi_SNDlPlay(9);
                MemKb10->touched = -1;
                return;
            }
            MemKb10->code = KEY_LEFT;
            MemKb10->repeat -= 7;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        DWCi_Coord2Rect(&keyboard10_C_BTN[i], &keyboard10_S_BTN, &rect);
        if (DWCi_TPlCheck(&rect)) {
            if (MemKb10->touched != i + FIRST_BUTTON) {
                goto release;
            }
            keyboard10_exchangeBack(i + FIRST_BUTTON);
            goto clear;
        }
    }
release:
    keyboard10_exchangeBack(-1);
clear:
    MemKb10->repeat = 0;
}

/* 0x02232B04 exchangeBack */
void keyboard10_exchangeBack(s32 key)
{
    if (key != MemKb10->pressed) {
        keyboard10_changeColor(key, 1);
        keyboard10_changeColor(MemKb10->pressed, 0);
        MemKb10->pressed = key;
    }
}

/* 0x02232944 key: the cross moves the cursor, A presses its key, B is the left arrow (public code) */
void keyboard10_key(void)
{
    s32 key;

    if (DWCi_IPTlCheckRepeat(0x20)) {
        keyboard10_moveFocus(0);
    }
    if (DWCi_IPTlCheckRepeat(0x40)) {
        keyboard10_moveFocus(1);
    }
    if (DWCi_IPTlCheckRepeat(0x10)) {
        keyboard10_moveFocus(2);
    }
    if (DWCi_IPTlCheckRepeat(0x80)) {
        keyboard10_moveFocus(3);
    }
    if (DWCi_IPTlCheckTrigger(1)) {
        key = MemKb10->cursorPos;
        if (key < DIGIT_KEYS) {
            if (MemKb10->digitsEnabled) {
                MemKb10->code = keyboard10_KEY_OUT[key];
                return;
            }
            DWCi_SNDlPlay(9);
            return;
        }
        if (key - FIRST_ARROW < 2) {
            if ((key - FIRST_ARROW == 0 && !MemKb10->leftEnabled) || (key - FIRST_ARROW == 1 && !MemKb10->rightEnabled)) {
                DWCi_SNDlPlay(9);
                return;
            }
            MemKb10->code = keyboard10_SKEY_OUT[key - FIRST_ARROW];
            return;
        }
        MemKb10->code = keyboard10_BTN_OUT[key - FIRST_BUTTON];
    }
    if (DWCi_IPTlCheckRepeat(2)) {
        if (!MemKb10->leftEnabled) {
            if (!MemKb10->buzzed) {
                DWCi_SNDlPlay(9);
                MemKb10->buzzed = TRUE;
            }
        } else {
            MemKb10->code = KEY_LEFT;
        }
    } else if (DWCi_IPTlCheckRelease(2)) {
        MemKb10->buzzed = FALSE;
    }
}

/* 0x022326B0 disp: moves a row of keys to y; the arrows are on row 3, row 4 is the two buttons */
void keyboard10_disp(s32 row, s32 y)
{
    const u8 keyCounts[5] = { 3, 3, 3, 1, 0 };
    const u8 arrowCounts[5] = { 0, 0, 0, 2, 0 };
    const u8 buttonCounts[5] = { 0, 0, 0, 0, 2 };
    s32 key = row * 3;
    s32 i;

    for (i = 0; i < keyCounts[row]; i++) {
        Ov03SetObjEffect(MemKb10->keyOams[key], 0, 0);
        Ov03SetObjPosition(MemKb10->keyOams[key], keyboard10_C_KEY[key].x, y);
        key++;
    }
    if (row < 4) {
        DWCi_FNTlDisp(MemKb10->rows[row], keyboard10_C_KEY[row * 3].x, y, MemKb10->rowCells[row], 2);
    }
    for (i = 0; i < arrowCounts[row]; i++) {
        Ov03SetObjEffect(MemKb10->arrowOams[i], 0, 0);
        Ov03SetObjPosition(MemKb10->arrowOams[i], keyboard10_C_SKEY[i].x, y);
    }
    for (i = 0; i < buttonCounts[row]; i++) {
        DWCi_CELLlSetEffect(MemKb10->buttons[i], -1, 0, 0);
        DWCi_CELLlSetPosition(MemKb10->buttons[i], -1, keyboard10_C_BTN[i].x, y);
    }
}

/* 0x022325D4 changeColor */
void keyboard10_changeColor(s32 key, s32 pressed)
{
    if (key < 0) {
        return;
    }
    if (key < DIGIT_KEYS) {
        Ov03SetObjMode(MemKb10->keyOams[key], 0, keyboard10_CL_KEY[pressed]);
    } else if (key - FIRST_ARROW < 2) {
        Ov03SetObjMode(MemKb10->arrowOams[key - FIRST_ARROW], 0, keyboard10_CL_KEY[pressed]);
    } else {
        DWCi_CELLlSetPalette(MemKb10->buttons[key - FIRST_BUTTON], -1, 0, keyboard10_CL_BTN[pressed]);
    }
}

/* 0x02232548 dispFocus: the buttons have a cursor of their own */
void keyboard10_dispFocus(void)
{
    s32 cell;

    if (MemKb10->cursorPos <= FIRST_ARROW + 1) {
        cell = 0x44;
    } else {
        cell = 0x45;
    }
    DWCi_CEINlSet(0, cell, DWCi_CELLlGetObj(MemKb10->cursor, 0));
    DWCi_CELLlSetPriority(MemKb10->cursor, -1, 2);
    DWCi_CELLlSetPosition(MemKb10->cursor, -1, keyboard10_C_FOCUS[MemKb10->cursorPos].x,
                       keyboard10_C_FOCUS[MemKb10->cursorPos].y);
}

/* The key the cursor moves to from each key: left, up, right, down; below 0: it depends on the key the cursor came from.
 * It stands here, as in the public version, because the compiler lists it behind the tables of disp. */
/* 0x0224FBDC */
const s8 keyboard10_MOVE_TBL[FIRST_BUTTON + 2][4] = {
    { 2, 12, 1, 3 }, { 0, 13, 2, 4 },  { 1, 13, 0, 5 },   { 5, 0, 4, 6 },   { 3, 1, 5, 7 },  { 4, 2, 3, 8 },   { 8, 3, 7, 9 },
    { 6, 4, 8, 10 }, { 7, 5, 6, 11 },  { 11, 6, 10, 12 }, { 9, 7, 11, 13 }, { 10, 8, 9, 13 }, { 13, 9, 13, 0 }, { 12, -1, 12, -2 },
};

/* 0x02232474 moveFocus: the way over the right button goes back to the column the cursor came from */
void keyboard10_moveFocus(s32 direction)
{
    s8 previous = MemKb10->cursorPos;
    s8 next;

    MemKb10->cursorPos = keyboard10_MOVE_TBL[previous][direction];
    next = MemKb10->cursorPos;
    if (next == FIRST_BUTTON + 1 && (direction == 1 || direction == 3)) {
        MemKb10->lastPos = previous;
    } else if (next == -1) {
        if (MemKb10->lastPos == 1 || MemKb10->lastPos == 10) {
            MemKb10->cursorPos = 10;
        } else {
            MemKb10->cursorPos = 11;
        }
    } else if (next == -2) {
        if (MemKb10->lastPos == 1 || MemKb10->lastPos == 10) {
            MemKb10->cursorPos = 1;
        } else {
            MemKb10->cursorPos = 2;
        }
    }
    keyboard10_dispFocus();
    DWCi_SNDlPlay(8);
}

/* 0x022323F4 taskEnd0: the buttons slide out first */
void keyboard10_taskEnd0(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    Ov03GetObjPosition(DWCi_CELLlGetObj(MemKb10->buttons[0], 0), (u32 *)&x, (u32 *)&y);
    y += 12;
    keyboard10_disp(4, y);
    if (y >= 192) {
        DWCi_TSKlChangeFunc(task, keyboard10_taskEnd1);
    }
}

/* 0x0223237C taskEnd1 */
void keyboard10_taskEnd1(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    Ov03GetObjPosition(MemKb10->keyOams[9], (u32 *)&x, (u32 *)&y);
    y += 12;
    keyboard10_disp(3, y);
    if (y >= 192) {
        DWCi_TSKlChangeFunc(task, keyboard10_taskEnd2);
    }
}

/* 0x02232304 taskEnd2 */
void keyboard10_taskEnd2(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    Ov03GetObjPosition(MemKb10->keyOams[6], (u32 *)&x, (u32 *)&y);
    y += 12;
    keyboard10_disp(2, y);
    if (y >= 192) {
        DWCi_TSKlChangeFunc(task, keyboard10_taskEnd3);
    }
}

/* 0x0223228C taskEnd3 */
void keyboard10_taskEnd3(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    Ov03GetObjPosition(MemKb10->keyOams[3], (u32 *)&x, (u32 *)&y);
    y += 12;
    keyboard10_disp(1, y);
    if (y >= 192) {
        DWCi_TSKlChangeFunc(task, keyboard10_taskEnd4);
    }
}

/* 0x02232214 taskEnd4 */
void keyboard10_taskEnd4(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    Ov03GetObjPosition(MemKb10->keyOams[0], (u32 *)&x, (u32 *)&y);
    y += 12;
    keyboard10_disp(0, y);
    if (y >= 192) {
        DWCi_TSKlChangeFunc(task, keyboard10_taskEnd5);
    }
}

/* 0x02232150 taskEnd5 */
void keyboard10_taskEnd5(Ov03Task *task, void *arg)
{
    s32 i;

    DWCi_TSKlDelete(0, task);
    for (i = 0; i < 4; i++) {
        DWCi_CELLlDelete(MemKb10->rowCells[i]);
        DWCi_FNTlDelete(MemKb10->rows[i]);
    }
    for (i = 0; i < 2; i++) {
        DWCi_CELLlDelete(MemKb10->buttons[i]);
    }
    for (i = 0; i < 2; i++) {
        DWCi_OBJlDelete(MemKb10->arrowOams[i]);
    }
    for (i = 0; i < DIGIT_KEYS; i++) {
        DWCi_OBJlDelete(MemKb10->keyOams[i]);
    }
    DWCi_HEAPlFree_(&MemKb10);
}
