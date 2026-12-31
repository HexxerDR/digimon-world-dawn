/* ov03_02232150: the number pad of the Wi-Fi setup screen (keyboard10.c of Nintendo's DWC utility). Our own C, but for three functions:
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

void func_ov03_02232150(Ov03Task *task, void *arg);
void func_ov03_02232214(Ov03Task *task, void *arg);
void func_ov03_0223228C(Ov03Task *task, void *arg);
void func_ov03_02232304(Ov03Task *task, void *arg);
void func_ov03_0223237C(Ov03Task *task, void *arg);
void func_ov03_022323F4(Ov03Task *task, void *arg);
void func_ov03_02232474(s32 direction);
void func_ov03_02232548(void);
void func_ov03_022325D4(s32 key, s32 pressed);
void func_ov03_022326B0(s32 row, s32 y);
void func_ov03_02232944(void);
void func_ov03_02232B04(s32 key);
void func_ov03_02232B50(void);
void func_ov03_02232D40(void);
void func_ov03_02232F10(void);
void func_ov03_022330EC(Ov03Task *task, void *arg);
void func_ov03_0223310C(Ov03Task *task, void *arg);
void func_ov03_02233190(Ov03Task *task, void *arg);
void func_ov03_0223322C(Ov03Task *task, void *arg);
void func_ov03_022332C8(Ov03Task *task, void *arg);
void func_ov03_02233364(Ov03Task *task, void *arg);

/* The order of the tables is that of the public version; it gives the ROM's layout. */
const u8 data_0224FAFC[2] = { 4, 5 }; /* the palettes of a button, normal and pressed */
const u8 data_0224FB04[2] = { 0x3c, 0x3d }; /* the cells of the buttons */
const u8 data_0224FB08[2] = { 2, 3 }; /* the palettes of a key */
const u8 data_0224FB00[2] = { 0x37, 0x38 }; /* the cells of the arrows */
const u8 data_0224FB10[3] = { KEY_LEFT, KEY_RIGHT, KEY_NONE }; /* the codes of the arrows */
const Ov03Point data_0224FB1C = { 28, 20 }; /* the size of an arrow */
const Ov03Point data_0224FB20 = { 120, 18 }; /* the size of a button */
const Ov03Point data_0224FB18 = { 12, 4 }; /* the size of a row's labels in characters */
const Ov03Point data_0224FB14 = { 28, 20 }; /* the size of a digit key */
const Ov03Point data_0224FB44[2] = { { 114, 145 }, { 146, 145 } }; /* the arrows */
const Ov03Point data_0224FB4C[2] = { { 4, 170 }, { 132, 170 } }; /* the buttons */
const u8 data_0224FB54[12] = { '7', '8', '9', '4', '5', '6', '1', '2', '3', '0' }; /* the codes of the digits */
const u16 data_0224FB60[13] = { '7', '8', '9', '4', '5', '6', '1', '2', '3', '0', ' ', ' ' }; /* the labels */
const Ov03Point data_0224FB7C[DIGIT_KEYS] = {
    { 82, 76 }, { 114, 76 }, { 146, 76 }, { 82, 99 }, { 114, 99 }, { 146, 99 }, { 82, 122 }, { 114, 122 }, { 146, 122 }, { 82, 145 },
};
/* the places of the cursor on each key */
const Ov03Point data_0224FBA4[FIRST_BUTTON + 2] = {
    { 80, 74 },   { 112, 74 },  { 144, 74 }, { 80, 97 },   { 112, 97 },  { 144, 97 }, { 80, 120 },
    { 112, 120 }, { 144, 120 }, { 80, 143 }, { 112, 143 }, { 144, 143 }, { 2, 168 },  { 130, 168 },
};
Ov03NumberPad *data_02253A40;

/* 0x022334A8 DWCi_KB10lInit */
void func_ov03_022334A8(void)
{
    u16 rect[4] = { 0, 1, 0, 0 };
    s32 objCount;
    u16 label[2];
    s32 i;
    s32 k;
    s32 j;

    rect[2] = data_0224FB14.x;
    rect[3] = data_0224FB14.y;
    data_02253A40 = func_ov03_0224BB24(sizeof(Ov03NumberPad), 4);
    data_02253A40->code = KEY_IDLE;
    data_02253A40->cursorPos = 0;
    data_02253A40->leftEnabled = TRUE;
    data_02253A40->digitsEnabled = TRUE;
    data_02253A40->rightEnabled = TRUE;
    for (i = 0; i < DIGIT_KEYS; i++) {
        data_02253A40->keyOams[i] = func_ov03_0224A998(0, 0x36);
        Ov03SetObjEffect(data_02253A40->keyOams[i], 0x200, 0);
        Ov03SetObjPriority(data_02253A40->keyOams[i], 3);
    }
    for (i = 0; i < 2; i++) {
        data_02253A40->arrowOams[i] = func_ov03_0224A998(0, data_0224FB00[i]);
        Ov03SetObjEffect(data_02253A40->arrowOams[i], 0x200, 0);
        Ov03SetObjPriority(data_02253A40->arrowOams[i], 3);
    }
    for (i = 0; i < 2; i++) {
        data_02253A40->buttons[i] = func_ov03_0224A950(0, data_0224FB04[i], 1);
        func_ov03_0224A560(data_02253A40->buttons[i], -1, 0x200, 0);
        func_ov03_0224A358(data_02253A40->buttons[i], -1, 3);
    }
    label[1] = 0;
    for (i = 0; i < 4; i++) {
        data_02253A40->rows[i] = func_ov03_0224B4E8(0, data_0224FB18.x, data_0224FB18.y, 0, &objCount, 0);
        k = i * 3;
        rect[0] = 0;
        for (j = 0; j < 3; j++, k++, rect[0] += 32) {
            label[0] = data_0224FB60[k];
            func_ov03_0224B034(data_02253A40->rows[i], rect[0], rect[1], rect[2], rect[3], 2, 0x480, label);
        }
        data_02253A40->rowCells[i] = func_ov03_0224A6B8(0, objCount, 0);
    }
    data_02253A40->cursor = func_ov03_0224A950(0, 0x44, 1);
    func_ov03_0224A560(data_02253A40->cursor, -1, 0x200, 0);
    func_ov03_0224A358(data_02253A40->cursor, -1, 2);
    data_02253A40->task = func_ov03_0224CD08(0, func_ov03_02233364, 0, 120);
    func_ov03_022326B0(0, 192);
}

/* 0x0223346C DWCi_KB10lEnd */
void func_ov03_0223346C(void)
{
    func_ov03_0224A62C(data_02253A40->cursor);
    func_ov03_0224CC74(data_02253A40->task, func_ov03_022323F4);
}

/* 0x02233458 DWCi_KB10lGet */
u8 func_ov03_02233458(void)
{
    return data_02253A40->code;
}

/* 0x02233444 DWCi_KB10lSetErase */
void func_ov03_02233444(u8 enabled)
{
    data_02253A40->leftEnabled = enabled;
}

/* 0x02233430 DWCi_KB10lSetInput */
void func_ov03_02233430(u8 enabled)
{
    data_02253A40->digitsEnabled = enabled;
}

/* 0x0223341C DWCi_KB10lSetShift */
void func_ov03_0223341C(u8 enabled)
{
    data_02253A40->rightEnabled = enabled;
}

/* 0x02233400 DWCi_KB10lIsInit */
BOOL func_ov03_02233400(void)
{
    return data_02253A40 != 0;
}

/* 0x02233364 taskStart0: the first row slides in */
void func_ov03_02233364(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    Ov03GetObjPosition(data_02253A40->keyOams[0], (u32 *)&x, (u32 *)&y);
    y -= 12;
    if (y > data_0224FB7C[0].y) {
        func_ov03_022326B0(0, y);
        return;
    }
    func_ov03_022326B0(0, data_0224FB7C[0].y);
    func_ov03_022326B0(1, 192);
    func_ov03_0224CC74(task, func_ov03_022332C8);
}

/* 0x022332C8 taskStart1 */
void func_ov03_022332C8(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    Ov03GetObjPosition(data_02253A40->keyOams[3], (u32 *)&x, (u32 *)&y);
    y -= 12;
    if (y > data_0224FB7C[3].y) {
        func_ov03_022326B0(1, y);
        return;
    }
    func_ov03_022326B0(1, data_0224FB7C[3].y);
    func_ov03_022326B0(2, 192);
    func_ov03_0224CC74(task, func_ov03_0223322C);
}

/* 0x0223322C taskStart2 */
void func_ov03_0223322C(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    Ov03GetObjPosition(data_02253A40->keyOams[6], (u32 *)&x, (u32 *)&y);
    y -= 12;
    if (y > data_0224FB7C[6].y) {
        func_ov03_022326B0(2, y);
        return;
    }
    func_ov03_022326B0(2, data_0224FB7C[6].y);
    func_ov03_022326B0(3, 192);
    func_ov03_0224CC74(task, func_ov03_02233190);
}

/* 0x02233190 taskStart3 */
void func_ov03_02233190(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    Ov03GetObjPosition(data_02253A40->keyOams[9], (u32 *)&x, (u32 *)&y);
    y -= 12;
    if (y > data_0224FB7C[9].y) {
        func_ov03_022326B0(3, y);
        return;
    }
    func_ov03_022326B0(3, data_0224FB7C[9].y);
    func_ov03_022326B0(4, 192);
    func_ov03_0224CC74(task, func_ov03_0223310C);
}

/* 0x0223310C taskStart4: the two buttons */
void func_ov03_0223310C(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    func_ov03_0224A320(data_02253A40->buttons[0], 0, &x, &y);
    y -= 12;
    if (y > data_0224FB4C[0].y) {
        func_ov03_022326B0(4, y);
        return;
    }
    func_ov03_022326B0(4, data_0224FB4C[0].y);
    func_ov03_02232548();
    func_ov03_0224CC74(task, func_ov03_022330EC);
}

/* 0x022330EC taskMain */
void func_ov03_022330EC(Ov03Task *task, void *arg)
{
    func_ov03_02232F10();
    func_ov03_02232D40();
    func_ov03_02232B50();
    func_ov03_02232944();
}

/* 0x02232F10 touchTriger: the key on which a touch starts (public code) */
void func_ov03_02232F10(void)
{
    Ov03Rect rect;
    s32 i;

    if (func_ov03_0224BDF8(&data_0225027C)) {
        data_02253A40->touched = -1;
        for (i = 0; i < DIGIT_KEYS; i++) {
            func_ov03_0224B6B8(&data_0224FB7C[i], &data_0224FB14, &rect);
            if (func_ov03_0224BDF8(&rect)) {
                if (!data_02253A40->digitsEnabled) {
                    func_ov03_02244D90(9);
                    return;
                }
                func_ov03_02244D90(0);
                data_02253A40->touched = i;
                return;
            }
        }
        for (i = 0; i < 2; i++) {
            func_ov03_0224B6B8(&data_0224FB44[i], &data_0224FB1C, &rect);
            if (func_ov03_0224BDF8(&rect)) {
                if ((i == 0 && !data_02253A40->leftEnabled) || (i == 1 && !data_02253A40->rightEnabled)) {
                    func_ov03_02244D90(9);
                    return;
                }
                func_ov03_02244D90(0);
                data_02253A40->touched = i + FIRST_ARROW;
                return;
            }
        }
        for (i = 0; i < 2; i++) {
            func_ov03_0224B6B8(&data_0224FB4C[i], &data_0224FB20, &rect);
            if (func_ov03_0224BDF8(&rect)) {
                func_ov03_02244D90(0);
                data_02253A40->touched = i + FIRST_BUTTON;
                return;
            }
        }
    }
}

/* the codes of the buttons; the table stands here, as in the public version, because the compiler lists it behind the one of Init */
const u8 data_0224FB0C[3] = { KEY_CANCEL, KEY_CONFIRM, KEY_NONE };

/* 0x02232D40 touchRelease: a key counts when the touch ends where it started (public code) */
void func_ov03_02232D40(void)
{
    Ov03Rect rect;
    s32 i;

    data_02253A40->code = KEY_NONE;
    if (func_ov03_0224BD20(&data_0225027C)) {
        for (i = 0; i < DIGIT_KEYS; i++) {
            func_ov03_0224B6B8(&data_0224FB7C[i], &data_0224FB14, &rect);
            if (func_ov03_0224BD20(&rect)) {
                if (data_02253A40->touched != i) {
                    return;
                }
                data_02253A40->code = data_0224FB54[i];
                data_02253A40->cursorPos = i;
                func_ov03_02232548();
                return;
            }
        }
        for (i = 0; i < 2; i++) {
            func_ov03_0224B6B8(&data_0224FB44[i], &data_0224FB1C, &rect);
            if (func_ov03_0224BD20(&rect)) {
                if (data_02253A40->touched != i + FIRST_ARROW) {
                    return;
                }
                data_02253A40->code = data_0224FB10[i];
                data_02253A40->cursorPos = i + FIRST_ARROW;
                func_ov03_02232548();
                return;
            }
        }
        for (i = 0; i < 2; i++) {
            func_ov03_0224B6B8(&data_0224FB4C[i], &data_0224FB20, &rect);
            if (func_ov03_0224BD20(&rect)) {
                if (data_02253A40->touched != i + FIRST_BUTTON) {
                    return;
                }
                data_02253A40->code = data_0224FB0C[i];
                data_02253A40->cursorPos = i + FIRST_BUTTON;
                func_ov03_02232548();
                return;
            }
        }
    }
}

/* 0x02232B50 touch: draws the key under the pen as pressed; the left arrow repeats while it is held */
void func_ov03_02232B50(void)
{
    Ov03Rect rect;
    s32 i;

    if (!func_ov03_0224BE64(&data_0225027C)) {
        goto release;
    }
    for (i = 0; i < DIGIT_KEYS; i++) {
        func_ov03_0224B6B8(&data_0224FB7C[i], &data_0224FB14, &rect);
        if (func_ov03_0224BE64(&rect)) {
            if (data_02253A40->touched != i) {
                goto release;
            }
            func_ov03_02232B04(i);
            goto clear;
        }
    }
    for (i = 0; i < 2; i++) {
        func_ov03_0224B6B8(&data_0224FB44[i], &data_0224FB1C, &rect);
        if (func_ov03_0224BE64(&rect)) {
            if (data_02253A40->touched != i + FIRST_ARROW) {
                goto release;
            }
            func_ov03_02232B04(i + FIRST_ARROW);
            if (i != 0) {
                goto clear;
            }
            data_02253A40->repeat++;
            if (data_02253A40->repeat < 40) {
                return;
            }
            if (!data_02253A40->leftEnabled) {
                func_ov03_02244D90(9);
                data_02253A40->touched = -1;
                return;
            }
            data_02253A40->code = KEY_LEFT;
            data_02253A40->repeat -= 7;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        func_ov03_0224B6B8(&data_0224FB4C[i], &data_0224FB20, &rect);
        if (func_ov03_0224BE64(&rect)) {
            if (data_02253A40->touched != i + FIRST_BUTTON) {
                goto release;
            }
            func_ov03_02232B04(i + FIRST_BUTTON);
            goto clear;
        }
    }
release:
    func_ov03_02232B04(-1);
clear:
    data_02253A40->repeat = 0;
}

/* 0x02232B04 exchangeBack */
void func_ov03_02232B04(s32 key)
{
    if (key != data_02253A40->pressed) {
        func_ov03_022325D4(key, 1);
        func_ov03_022325D4(data_02253A40->pressed, 0);
        data_02253A40->pressed = key;
    }
}

/* 0x02232944 key: the cross moves the cursor, A presses its key, B is the left arrow (public code) */
void func_ov03_02232944(void)
{
    s32 key;

    if (func_ov03_0224BEF4(0x20)) {
        func_ov03_02232474(0);
    }
    if (func_ov03_0224BEF4(0x40)) {
        func_ov03_02232474(1);
    }
    if (func_ov03_0224BEF4(0x10)) {
        func_ov03_02232474(2);
    }
    if (func_ov03_0224BEF4(0x80)) {
        func_ov03_02232474(3);
    }
    if (func_ov03_0224BF18(1)) {
        key = data_02253A40->cursorPos;
        if (key < DIGIT_KEYS) {
            if (data_02253A40->digitsEnabled) {
                data_02253A40->code = data_0224FB54[key];
                return;
            }
            func_ov03_02244D90(9);
            return;
        }
        if (key - FIRST_ARROW < 2) {
            if ((key - FIRST_ARROW == 0 && !data_02253A40->leftEnabled) || (key - FIRST_ARROW == 1 && !data_02253A40->rightEnabled)) {
                func_ov03_02244D90(9);
                return;
            }
            data_02253A40->code = data_0224FB10[key - FIRST_ARROW];
            return;
        }
        data_02253A40->code = data_0224FB0C[key - FIRST_BUTTON];
    }
    if (func_ov03_0224BEF4(2)) {
        if (!data_02253A40->leftEnabled) {
            if (!data_02253A40->buzzed) {
                func_ov03_02244D90(9);
                data_02253A40->buzzed = TRUE;
            }
        } else {
            data_02253A40->code = KEY_LEFT;
        }
    } else if (func_ov03_0224BED0(2)) {
        data_02253A40->buzzed = FALSE;
    }
}

/* 0x022326B0 disp: moves a row of keys to y; the arrows are on row 3, row 4 is the two buttons */
void func_ov03_022326B0(s32 row, s32 y)
{
    const u8 keyCounts[5] = { 3, 3, 3, 1, 0 };
    const u8 arrowCounts[5] = { 0, 0, 0, 2, 0 };
    const u8 buttonCounts[5] = { 0, 0, 0, 0, 2 };
    s32 key = row * 3;
    s32 i;

    for (i = 0; i < keyCounts[row]; i++) {
        Ov03SetObjEffect(data_02253A40->keyOams[key], 0, 0);
        Ov03SetObjPosition(data_02253A40->keyOams[key], data_0224FB7C[key].x, y);
        key++;
    }
    if (row < 4) {
        func_ov03_0224AF84(data_02253A40->rows[row], data_0224FB7C[row * 3].x, y, data_02253A40->rowCells[row], 2);
    }
    for (i = 0; i < arrowCounts[row]; i++) {
        Ov03SetObjEffect(data_02253A40->arrowOams[i], 0, 0);
        Ov03SetObjPosition(data_02253A40->arrowOams[i], data_0224FB44[i].x, y);
    }
    for (i = 0; i < buttonCounts[row]; i++) {
        func_ov03_0224A560(data_02253A40->buttons[i], -1, 0, 0);
        func_ov03_0224A3CC(data_02253A40->buttons[i], -1, data_0224FB4C[i].x, y);
    }
}

/* 0x022325D4 changeColor */
void func_ov03_022325D4(s32 key, s32 pressed)
{
    if (key < 0) {
        return;
    }
    if (key < DIGIT_KEYS) {
        Ov03SetObjMode(data_02253A40->keyOams[key], 0, data_0224FB08[pressed]);
    } else if (key - FIRST_ARROW < 2) {
        Ov03SetObjMode(data_02253A40->arrowOams[key - FIRST_ARROW], 0, data_0224FB08[pressed]);
    } else {
        func_ov03_0224A4D8(data_02253A40->buttons[key - FIRST_BUTTON], -1, 0, data_0224FAFC[pressed]);
    }
}

/* 0x02232548 dispFocus: the buttons have a cursor of their own */
void func_ov03_02232548(void)
{
    s32 cell;

    if (data_02253A40->cursorPos <= FIRST_ARROW + 1) {
        cell = 0x44;
    } else {
        cell = 0x45;
    }
    func_ov03_0224A9D0(0, cell, func_ov03_0224A620(data_02253A40->cursor, 0));
    func_ov03_0224A358(data_02253A40->cursor, -1, 2);
    func_ov03_0224A3CC(data_02253A40->cursor, -1, data_0224FBA4[data_02253A40->cursorPos].x,
                       data_0224FBA4[data_02253A40->cursorPos].y);
}

/* The key the cursor moves to from each key: left, up, right, down; below 0: it depends on the key the cursor came from.
 * It stands here, as in the public version, because the compiler lists it behind the tables of disp. */
const s8 data_0224FBDC[FIRST_BUTTON + 2][4] = {
    { 2, 12, 1, 3 }, { 0, 13, 2, 4 },  { 1, 13, 0, 5 },   { 5, 0, 4, 6 },   { 3, 1, 5, 7 },  { 4, 2, 3, 8 },   { 8, 3, 7, 9 },
    { 6, 4, 8, 10 }, { 7, 5, 6, 11 },  { 11, 6, 10, 12 }, { 9, 7, 11, 13 }, { 10, 8, 9, 13 }, { 13, 9, 13, 0 }, { 12, -1, 12, -2 },
};

/* 0x02232474 moveFocus: the way over the right button goes back to the column the cursor came from */
void func_ov03_02232474(s32 direction)
{
    s8 previous = data_02253A40->cursorPos;
    s8 next;

    data_02253A40->cursorPos = data_0224FBDC[previous][direction];
    next = data_02253A40->cursorPos;
    if (next == FIRST_BUTTON + 1 && (direction == 1 || direction == 3)) {
        data_02253A40->lastPos = previous;
    } else if (next == -1) {
        if (data_02253A40->lastPos == 1 || data_02253A40->lastPos == 10) {
            data_02253A40->cursorPos = 10;
        } else {
            data_02253A40->cursorPos = 11;
        }
    } else if (next == -2) {
        if (data_02253A40->lastPos == 1 || data_02253A40->lastPos == 10) {
            data_02253A40->cursorPos = 1;
        } else {
            data_02253A40->cursorPos = 2;
        }
    }
    func_ov03_02232548();
    func_ov03_02244D90(8);
}

/* 0x022323F4 taskEnd0: the buttons slide out first */
void func_ov03_022323F4(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    Ov03GetObjPosition(func_ov03_0224A620(data_02253A40->buttons[0], 0), (u32 *)&x, (u32 *)&y);
    y += 12;
    func_ov03_022326B0(4, y);
    if (y >= 192) {
        func_ov03_0224CC74(task, func_ov03_0223237C);
    }
}

/* 0x0223237C taskEnd1 */
void func_ov03_0223237C(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    Ov03GetObjPosition(data_02253A40->keyOams[9], (u32 *)&x, (u32 *)&y);
    y += 12;
    func_ov03_022326B0(3, y);
    if (y >= 192) {
        func_ov03_0224CC74(task, func_ov03_02232304);
    }
}

/* 0x02232304 taskEnd2 */
void func_ov03_02232304(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    Ov03GetObjPosition(data_02253A40->keyOams[6], (u32 *)&x, (u32 *)&y);
    y += 12;
    func_ov03_022326B0(2, y);
    if (y >= 192) {
        func_ov03_0224CC74(task, func_ov03_0223228C);
    }
}

/* 0x0223228C taskEnd3 */
void func_ov03_0223228C(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    Ov03GetObjPosition(data_02253A40->keyOams[3], (u32 *)&x, (u32 *)&y);
    y += 12;
    func_ov03_022326B0(1, y);
    if (y >= 192) {
        func_ov03_0224CC74(task, func_ov03_02232214);
    }
}

/* 0x02232214 taskEnd4 */
void func_ov03_02232214(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    Ov03GetObjPosition(data_02253A40->keyOams[0], (u32 *)&x, (u32 *)&y);
    y += 12;
    func_ov03_022326B0(0, y);
    if (y >= 192) {
        func_ov03_0224CC74(task, func_ov03_02232150);
    }
}

/* 0x02232150 taskEnd5 */
void func_ov03_02232150(Ov03Task *task, void *arg)
{
    s32 i;

    func_ov03_0224CC54(0, task);
    for (i = 0; i < 4; i++) {
        func_ov03_0224A62C(data_02253A40->rowCells[i]);
        func_ov03_0224B4BC(data_02253A40->rows[i]);
    }
    for (i = 0; i < 2; i++) {
        func_ov03_0224A62C(data_02253A40->buttons[i]);
    }
    for (i = 0; i < 2; i++) {
        func_ov03_0224C4B8(data_02253A40->arrowOams[i]);
    }
    for (i = 0; i < DIGIT_KEYS; i++) {
        func_ov03_0224C4B8(data_02253A40->keyOams[i]);
    }
    func_ov03_0224BAD4(&data_02253A40);
}
