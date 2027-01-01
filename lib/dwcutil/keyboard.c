/* keyboard.c (ov03, 0x022302FC): the keyboard of the Wi-Fi setup screen (keyboard.c of Nintendo's DWC utility). Our own C.
 * Four rows of character keys in three modes, two keys that switch the mode, a space and a backspace key, and two buttons under
 * them, all used by touch or with the pad. The rows slide up into place one after the other and back down again.
 * The keys have one numbering: the 47 character keys, the four special keys (capitals, shift, space, backspace), the two buttons.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "ov03_util.h"

#define CHAR_KEYS 47
#define SPECIAL_KEYS 4
#define FIRST_SPECIAL CHAR_KEYS
#define FIRST_BUTTON (FIRST_SPECIAL + SPECIAL_KEYS)

/* modes of the character keys */
#define MODE_LOWER 0
#define MODE_SHIFTED 1
#define MODE_CAPITALS 2

/* codes of keys that are no characters */
#define KEY_NONE 0
#define KEY_BACKSPACE 0x80
#define KEY_CANCEL 0x82
#define KEY_CONFIRM 0x83
#define KEY_IDLE 0xff

typedef struct {
    Ov03Text *labels[3][4]; /* 0x000: per mode and row */
    Ov03Oam *charOams[CHAR_KEYS]; /* 0x030 */
    Ov03Oam *specialOams[SPECIAL_KEYS]; /* 0x0ec */
    Ov03Cell *buttons[2]; /* 0x0fc */
    Ov03Cell *labelCells[4]; /* 0x104: the sprites that show each row's labels */
    Ov03Cell *cursor; /* 0x114 */
    Ov03Task *task; /* 0x118 */
    u8 key; /* 0x11c: the code of the key entered in this frame */
    u8 mode; /* 0x11d */
    s8 touched; /* 0x11e: the key the touch started on */
    s8 pressed; /* 0x11f: the key drawn as pressed */
    s8 lastPos; /* 0x120: the key the cursor came from */
    s8 cursorPos; /* 0x121 */
    u8 repeat; /* 0x122: how long the backspace has been held */
    u8 backspaceEnabled; /* 0x123 */
    u8 charsEnabled; /* 0x124 */
    u8 errorPlayed; /* 0x125: the error sound of a B press has played */
} Ov03Keyboard;

void keyboard_taskEnd5(Ov03Task *task, void *arg);
void keyboard_taskEnd4(Ov03Task *task, void *arg);
void keyboard_taskEnd3(Ov03Task *task, void *arg);
void keyboard_taskEnd2(Ov03Task *task, void *arg);
void keyboard_taskEnd1(Ov03Task *task, void *arg);
void keyboard_taskEnd0(Ov03Task *task, void *arg);
void keyboard_moveFocus(s32 direction);
void keyboard_dispFocus(void);
void keyboard_changeColor(s32 key, s32 pressed);
void changePage(s32 mode);
void keyboard_disp(s32 mode, s32 row, s32 y);
void keyboard_key(void);
void keyboard_exchangeBack(s32 key);
void keyboard_touch(void);
void pushShift(void);
void pushCaps(void);
void keyboard_touchRelease(void);
void keyboard_touchTriger(void);
void keyboard_taskMain(Ov03Task *task, void *arg);
void keyboard_taskStart4(Ov03Task *task, void *arg);
void keyboard_taskStart3(Ov03Task *task, void *arg);
void keyboard_taskStart2(Ov03Task *task, void *arg);
void keyboard_taskStart1(Ov03Task *task, void *arg);
void keyboard_taskStart0(Ov03Task *task, void *arg);

/* The order of the tables is that of the public version except for keyboard_CN_SKEY and keyboard_SKEY_OUT (cells and codes of the special
 * keys), which stand with the two other tables of the special keys. Their place was found by a script that tried orders in the
 * size-sort model, so it is not proven to be the original order. Allowed by the owner for this file only. */
/* 0x0224F834 */
const u8 keyboard_CL_BTN[2] = { 4, 5 }; /* the palettes of a button, normal and pressed */
/* 0x0224F838 */
const u8 keyboard_CN_BTN[2] = { 0x3c, 0x3d }; /* the cells of the buttons */
/* 0x0224F830 */
const u8 keyboard_CL_KEY[2] = { 2, 3 }; /* the palettes of a key */
/* 0x0224F83C */
const u8 keyboard_BTN_OUT[3] = { KEY_CANCEL, KEY_CONFIRM, KEY_NONE }; /* the codes of the buttons */
/* 0x0224F84C */
const Ov03Point keyboard_S_KEY = { 17, 18 }; /* the size of a character key */
/* 0x0224F844 */
const Ov03Point keyboard_S_CANV = { 28, 2 }; /* the size of a row's labels in characters */
/* 0x0224F848 */
const Ov03Point keyboard_S_BTN = { 120, 18 }; /* the size of a button */
/* 0x0224F870 */
const Ov03Point keyboard_C_BTN[2] = { { 4, 170 }, { 132, 170 } }; /* the buttons */
/* the places of the character keys */
/* 0x0224F898 */
const Ov03Point keyboard_C_KEY[CHAR_KEYS] = {
    { 4, 81 },    { 22, 81 },   { 40, 81 },   { 58, 81 },   { 76, 81 },   { 94, 81 },   { 112, 81 },  { 130, 81 },
    { 148, 81 },  { 166, 81 },  { 184, 81 },  { 202, 81 },  { 32, 103 },  { 50, 103 },  { 68, 103 },  { 86, 103 },
    { 104, 103 }, { 122, 103 }, { 140, 103 }, { 158, 103 }, { 176, 103 }, { 194, 103 }, { 212, 103 }, { 230, 103 },
    { 37, 125 },  { 55, 125 },  { 73, 125 },  { 91, 125 },  { 109, 125 }, { 127, 125 }, { 145, 125 }, { 163, 125 },
    { 181, 125 }, { 199, 125 }, { 217, 125 }, { 235, 125 }, { 45, 147 },  { 63, 147 },  { 81, 147 },  { 99, 147 },
    { 117, 147 }, { 135, 147 }, { 153, 147 }, { 171, 147 }, { 189, 147 }, { 207, 147 }, { 225, 147 },
};
/* the places of the cursor on each key */
/* 0x0224F954 */
const Ov03Point keyboard_C_FOCUS[FIRST_BUTTON + 2] = {
    { 2, 79 },    { 20, 79 },   { 38, 79 },   { 56, 79 },   { 74, 79 },   { 92, 79 },   { 110, 79 },  { 128, 79 },
    { 146, 79 },  { 164, 79 },  { 182, 79 },  { 200, 79 },  { 30, 101 },  { 48, 101 },  { 66, 101 },  { 84, 101 },
    { 102, 101 }, { 120, 101 }, { 138, 101 }, { 156, 101 }, { 174, 101 }, { 192, 101 }, { 210, 101 }, { 228, 101 },
    { 35, 123 },  { 53, 123 },  { 71, 123 },  { 89, 123 },  { 107, 123 }, { 125, 123 }, { 143, 123 }, { 161, 123 },
    { 179, 123 }, { 197, 123 }, { 215, 123 }, { 233, 123 }, { 43, 145 },  { 61, 145 },  { 79, 145 },  { 97, 145 },
    { 115, 145 }, { 133, 145 }, { 151, 145 }, { 169, 145 }, { 187, 145 }, { 205, 145 }, { 223, 145 }, { 2, 101 },
    { 2, 123 },   { 2, 145 },   { 218, 79 },  { 2, 168 },   { 130, 168 },
};
/* 0x0224F840 */
const u8 keyboard_CN_SKEY[SPECIAL_KEYS] = { 0x3a, 0x3b, 0x35, 0x39 }; /* the cells of the special keys */
/* 0x0224F868 */
const u8 keyboard_SKEY_OUT[SPECIAL_KEYS + 1] = { 0xff, 0xff, ' ', KEY_BACKSPACE, KEY_NONE }; /* the codes of the special keys */
/* the codes and the labels of the character keys in each mode */
/* 0x02250664 */
char *KEY_OUT[3] = {
    "1234567890-=qwertyuiop[]asdfghjkl;'`zxcvbnm,./\\",
    "!@#$%^&*()_+QWERTYUIOP{}ASDFGHJKL:\"~ZXCVBNM<>?|",
    "1234567890-=QWERTYUIOP[]ASDFGHJKL;'`ZXCVBNM,./\\",
};
/* 0x02250670 */
u16 *keyboard_KEY_CHR[3] = {
    L"1234567890-=qwertyuiop[]asdfghjkl;'`zxcvbnm,./\\ ",
    L"!@#$%^&*()_+QWERTYUIOP{}ASDFGHJKL:\"~ZXCVBNM<>?| ",
    L"1234567890-=QWERTYUIOP[]ASDFGHJKL;'`ZXCVBNM,./\\ ",
};
/* 0x0225067C */
s32 SKEY_TOUCH_SND[SPECIAL_KEYS] = { 0, 0, 0, 2 }; /* the sound of each special key */
/* 0x0224F878 */
const Ov03Point keyboard_C_SKEY[SPECIAL_KEYS] = { { 4, 103 }, { 4, 125 }, { 4, 147 }, { 220, 81 } }; /* the special keys */
/* 0x0224F888 */
const Ov03Point keyboard_S_SKEY[SPECIAL_KEYS] = { { 27, 18 }, { 32, 18 }, { 40, 18 }, { 32, 18 } }; /* their sizes */
/* 0x02253A3C */
Ov03Keyboard *MemKb;

/* 0x02231DA0 DWCi_KBlInit */
void DWCi_KBlInit(void)
{
    u16 rect[4] = { 0, 0, 0, 0 };
    s32 objCount;
    u16 label[2];
    s32 i;
    s32 n;
    s32 j;
    s32 k;

    rect[2] = keyboard_S_KEY.x;
    rect[3] = keyboard_S_KEY.y;
    MemKb = DWCi_HEAPlAllocEx(sizeof(Ov03Keyboard), 4);
    MemKb->key = KEY_IDLE;
    MemKb->cursorPos = 0;
    MemKb->backspaceEnabled = TRUE;
    MemKb->charsEnabled = TRUE;
    for (i = 0; i < CHAR_KEYS; i++) {
        MemKb->charOams[i] = DWCi_CEINlSetExObj(0, 0x34);
        Ov03SetObjEffect(MemKb->charOams[i], 0x200, 0);
        Ov03SetObjPriority(MemKb->charOams[i], 3);
    }
    for (i = 0; i < SPECIAL_KEYS; i++) {
        MemKb->specialOams[i] = DWCi_CEINlSetExObj(0, keyboard_CN_SKEY[i]);
        Ov03SetObjEffect(MemKb->specialOams[i], 0x200, 0);
        Ov03SetObjPriority(MemKb->specialOams[i], 3);
    }
    for (i = 0; i < 2; i++) {
        MemKb->buttons[i] = DWCi_CEINlSetExCell(0, keyboard_CN_BTN[i], 1);
        DWCi_CELLlSetEffect(MemKb->buttons[i], -1, 0x200, 0);
        DWCi_CELLlSetPriority(MemKb->buttons[i], -1, 3);
    }
    label[1] = 0;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            Ov03Text *text = DWCi_FNTlFormEx(0, keyboard_S_CANV.x, keyboard_S_CANV.y, 0, &objCount, 0);

            MemKb->labels[i][j] = text;
            n = j * 12;
            rect[0] = 0;
            for (k = 0; k < 12; k++, rect[0] += 18, n++) {
                label[0] = keyboard_KEY_CHR[i][n];
                DWCi_FNTlDrawRect(MemKb->labels[i][j], rect[0], rect[1], rect[2], rect[3], 2, 0x480, label);
            }
            if (i == 0) {
                MemKb->labelCells[j] = DWCi_CELLlForm(0, objCount, 1);
            }
        }
    }
    MemKb->cursor = DWCi_CEINlSetExCell(0, 0x40, 1);
    DWCi_CELLlSetEffect(MemKb->cursor, -1, 0x200, 0);
    DWCi_CELLlSetPriority(MemKb->cursor, -1, 2);
    MemKb->task = DWCi_TSKlForm(0, keyboard_taskStart0, 0, 120);
    keyboard_disp(MemKb->mode, 0, 192);
}

/* 0x02231D64 DWCi_KBlEnd */
void DWCi_KBlEnd(void)
{
    DWCi_CELLlDelete(MemKb->cursor);
    DWCi_TSKlChangeFunc(MemKb->task, keyboard_taskEnd0);
}

/* 0x02231D50 DWCi_KBlGet */
u8 DWCi_KBlGet(void)
{
    return MemKb->key;
}

/* 0x02231D3C DWCi_KBlSetErase */
void DWCi_KBlSetErase(u8 enabled)
{
    MemKb->backspaceEnabled = enabled;
}

/* 0x02231D28 DWCi_KBlSetInput */
void DWCi_KBlSetInput(u8 enabled)
{
    MemKb->charsEnabled = enabled;
}

/* 0x02231D0C DWCi_KBlIsInit */
BOOL DWCi_KBlIsInit(void)
{
    return MemKb != 0;
}

/* 0x02231C5C taskStart0: the first row slides in */
void keyboard_taskStart0(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    Ov03GetObjPosition(MemKb->charOams[0], (u32 *)&x, (u32 *)&y);
    y -= 12;
    if (y > keyboard_C_KEY[0].y) {
        keyboard_disp(MemKb->mode, 0, y);
        return;
    }
    keyboard_disp(MemKb->mode, 0, keyboard_C_KEY[0].y);
    keyboard_disp(MemKb->mode, 1, 192);
    DWCi_TSKlChangeFunc(task, keyboard_taskStart1);
}

/* 0x02231BAC taskStart1 */
void keyboard_taskStart1(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    Ov03GetObjPosition(MemKb->charOams[12], (u32 *)&x, (u32 *)&y);
    y -= 12;
    if (y > keyboard_C_KEY[12].y) {
        keyboard_disp(MemKb->mode, 1, y);
        return;
    }
    keyboard_disp(MemKb->mode, 1, keyboard_C_KEY[12].y);
    keyboard_disp(MemKb->mode, 2, 192);
    DWCi_TSKlChangeFunc(task, keyboard_taskStart2);
}

/* 0x02231AFC taskStart2 */
void keyboard_taskStart2(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    Ov03GetObjPosition(MemKb->charOams[24], (u32 *)&x, (u32 *)&y);
    y -= 12;
    if (y > keyboard_C_KEY[24].y) {
        keyboard_disp(MemKb->mode, 2, y);
        return;
    }
    keyboard_disp(MemKb->mode, 2, keyboard_C_KEY[24].y);
    keyboard_disp(MemKb->mode, 3, 192);
    DWCi_TSKlChangeFunc(task, keyboard_taskStart3);
}

/* 0x02231A4C taskStart3 */
void keyboard_taskStart3(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    Ov03GetObjPosition(MemKb->charOams[36], (u32 *)&x, (u32 *)&y);
    y -= 12;
    if (y > keyboard_C_KEY[36].y) {
        keyboard_disp(MemKb->mode, 3, y);
        return;
    }
    keyboard_disp(MemKb->mode, 3, keyboard_C_KEY[36].y);
    keyboard_disp(MemKb->mode, 4, 192);
    DWCi_TSKlChangeFunc(task, keyboard_taskStart4);
}

/* 0x022319B0 taskStart4: the two buttons */
void keyboard_taskStart4(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    DWCi_CELLlGetPosition(MemKb->buttons[0], 0, &x, &y);
    y -= 12;
    if (y > keyboard_C_BTN[0].y) {
        keyboard_disp(MemKb->mode, 4, y);
        return;
    }
    keyboard_disp(MemKb->mode, 4, keyboard_C_BTN[0].y);
    keyboard_dispFocus();
    DWCi_TSKlChangeFunc(task, keyboard_taskMain);
}

/* 0x02231990 taskMain */
void keyboard_taskMain(Ov03Task *task, void *arg)
{
    keyboard_touchTriger();
    keyboard_touchRelease();
    keyboard_touch();
    keyboard_key();
}

/* 0x022317A8 touchTriger: the key on which a touch starts */
void keyboard_touchTriger(void)
{
    Ov03Rect rect;
    s32 i;

    if (!DWCi_TPlCheckTrigger(&DWCi_R_SCR)) {
        return;
    }
    MemKb->touched = -1;
    for (i = 0; i < CHAR_KEYS; i++) {
        DWCi_Coord2Rect(&keyboard_C_KEY[i], &keyboard_S_KEY, &rect);
        if (DWCi_TPlCheckTrigger(&rect)) {
            if (!MemKb->charsEnabled) {
                DWCi_SNDlPlay(9);
                return;
            }
            DWCi_SNDlPlay(0);
            MemKb->touched = i;
            return;
        }
    }
    for (i = 0; i < SPECIAL_KEYS; i++) {
        DWCi_Coord2Rect(&keyboard_C_SKEY[i], &keyboard_S_SKEY[i], &rect);
        if (DWCi_TPlCheckTrigger(&rect)) {
            if ((i == 3 && !MemKb->backspaceEnabled) || (i == 2 && !MemKb->charsEnabled)) {
                DWCi_SNDlPlay(9);
                return;
            }
            DWCi_SNDlPlay(SKEY_TOUCH_SND[i]);
            MemKb->touched = i + FIRST_SPECIAL;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        DWCi_Coord2Rect(&keyboard_C_BTN[i], &keyboard_S_BTN, &rect);
        if (DWCi_TPlCheckTrigger(&rect)) {
            DWCi_SNDlPlay(0);
            MemKb->touched = i + FIRST_BUTTON;
            return;
        }
    }
}

/* 0x022314C0 touchRelease: a key counts when the touch ends where it started */
void keyboard_touchRelease(void)
{
    Ov03Rect rect;
    s32 i;

    MemKb->key = KEY_NONE;
    if (!DWCi_TPlCheckRelease(&DWCi_R_SCR)) {
        return;
    }
    for (i = 0; i < CHAR_KEYS; i++) {
        DWCi_Coord2Rect(&keyboard_C_KEY[i], &keyboard_S_KEY, &rect);
        if (DWCi_TPlCheckRelease(&rect)) {
            if (MemKb->touched != i) {
                return;
            }
            MemKb->key = KEY_OUT[MemKb->mode][i];
            if (MemKb->mode == MODE_SHIFTED) {
                changePage(MODE_LOWER);
            }
            MemKb->cursorPos = i;
            keyboard_dispFocus();
            return;
        }
    }
    for (i = 2; i < SPECIAL_KEYS; i++) {
        DWCi_Coord2Rect(&keyboard_C_SKEY[i], &keyboard_S_SKEY[i], &rect);
        if (DWCi_TPlCheckRelease(&rect)) {
            if (MemKb->touched != i + FIRST_SPECIAL) {
                return;
            }
            MemKb->key = keyboard_SKEY_OUT[i];
            if (MemKb->mode == MODE_SHIFTED) {
                changePage(MODE_LOWER);
            }
            MemKb->cursorPos = i + FIRST_SPECIAL;
            keyboard_dispFocus();
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        DWCi_Coord2Rect(&keyboard_C_BTN[i], &keyboard_S_BTN, &rect);
        if (DWCi_TPlCheckRelease(&rect)) {
            if (MemKb->touched != i + FIRST_BUTTON) {
                return;
            }
            MemKb->key = keyboard_BTN_OUT[i];
            MemKb->cursorPos = i + FIRST_BUTTON;
            keyboard_dispFocus();
            return;
        }
    }
    DWCi_Coord2Rect(&keyboard_C_SKEY[0], &keyboard_S_SKEY[0], &rect);
    if (DWCi_TPlCheckRelease(&rect)) {
        if (MemKb->touched == FIRST_SPECIAL) {
            pushCaps();
            MemKb->cursorPos = FIRST_SPECIAL;
            keyboard_dispFocus();
            return;
        }
    } else {
        DWCi_Coord2Rect(&keyboard_C_SKEY[1], &keyboard_S_SKEY[1], &rect);
        if (DWCi_TPlCheckRelease(&rect) && MemKb->touched == FIRST_SPECIAL + 1) {
            pushShift();
            MemKb->cursorPos = FIRST_SPECIAL + 1;
            keyboard_dispFocus();
        }
    }
}

/* 0x02231488 pushCaps */
void pushCaps(void)
{
    changePage(MemKb->mode == MODE_CAPITALS ? MODE_LOWER : MODE_CAPITALS);
    DWCi_SNDlPlay(1);
}

/* 0x02231450 pushShift */
void pushShift(void)
{
    changePage(MemKb->mode != MODE_SHIFTED ? MODE_SHIFTED : MODE_LOWER);
    DWCi_SNDlPlay(1);
}

/* 0x0223124C touch: draws the key under the pen as pressed; the backspace repeats while it is held */
void keyboard_touch(void)
{
    Ov03Rect rect;
    s32 i;

    if (!DWCi_TPlCheck(&DWCi_R_SCR)) {
        goto release;
    }
    for (i = 0; i < CHAR_KEYS; i++) {
        DWCi_Coord2Rect(&keyboard_C_KEY[i], &keyboard_S_KEY, &rect);
        if (DWCi_TPlCheck(&rect)) {
            if (MemKb->touched != i) {
                goto release;
            }
            keyboard_exchangeBack(i);
            goto clear;
        }
    }
    for (i = 2; i < SPECIAL_KEYS; i++) {
        DWCi_Coord2Rect(&keyboard_C_SKEY[i], &keyboard_S_SKEY[i], &rect);
        if (DWCi_TPlCheck(&rect)) {
            if (MemKb->touched != i + FIRST_SPECIAL) {
                goto release;
            }
            keyboard_exchangeBack(i + FIRST_SPECIAL);
            if (i != 3) {
                return;
            }
            MemKb->repeat++;
            if (MemKb->repeat < 40) {
                return;
            }
            if (!MemKb->backspaceEnabled) {
                DWCi_SNDlPlay(9);
                MemKb->touched = -1;
                return;
            }
            MemKb->key = KEY_BACKSPACE;
            MemKb->repeat -= 7;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        DWCi_Coord2Rect(&keyboard_C_BTN[i], &keyboard_S_BTN, &rect);
        if (DWCi_TPlCheck(&rect)) {
            if (MemKb->touched != i + FIRST_BUTTON) {
                goto release;
            }
            keyboard_exchangeBack(i + FIRST_BUTTON);
            goto clear;
        }
    }
release:
    keyboard_exchangeBack(-1);
clear:
    MemKb->repeat = 0;
}

/* 0x022311F8 exchangeBack */
void keyboard_exchangeBack(s32 key)
{
    if (key != MemKb->pressed) {
        keyboard_changeColor(key, 1);
        keyboard_changeColor(MemKb->pressed, 0);
        MemKb->pressed = key;
    }
}

/* 0x02230FCC key: the cross moves the cursor, A presses its key, B is the backspace, X the capitals and Y the shift key */
void keyboard_key(void)
{
    s32 key;

    if (DWCi_IPTlCheckRepeat(0x20)) {
        keyboard_moveFocus(0);
    }
    if (DWCi_IPTlCheckRepeat(0x40)) {
        keyboard_moveFocus(1);
    }
    if (DWCi_IPTlCheckRepeat(0x10)) {
        keyboard_moveFocus(2);
    }
    if (DWCi_IPTlCheckRepeat(0x80)) {
        keyboard_moveFocus(3);
    }
    if (DWCi_IPTlCheckTrigger(1)) {
        key = MemKb->cursorPos;
        if (key < CHAR_KEYS) {
            if (!MemKb->charsEnabled) {
                DWCi_SNDlPlay(9);
                return;
            }
            MemKb->key = KEY_OUT[MemKb->mode][key];
            if (MemKb->mode != MODE_SHIFTED) {
                return;
            }
            changePage(MODE_LOWER);
            return;
        }
        if (key - FIRST_SPECIAL < SPECIAL_KEYS) {
            switch (key - FIRST_SPECIAL) {
            case 0:
                pushCaps();
                return;
            case 1:
                pushShift();
                return;
            case 2:
                if (!MemKb->charsEnabled) {
                    DWCi_SNDlPlay(9);
                    return;
                }
                break;
            case 3:
                if (!MemKb->backspaceEnabled) {
                    DWCi_SNDlPlay(9);
                    return;
                }
                break;
            }
            if (MemKb->mode == MODE_SHIFTED) {
                changePage(MODE_LOWER);
            }
            MemKb->key = keyboard_SKEY_OUT[key - FIRST_SPECIAL];
            return;
        }
        MemKb->key = keyboard_BTN_OUT[key - FIRST_BUTTON];
    }
    if (DWCi_IPTlCheckRepeat(2)) {
        if (!MemKb->backspaceEnabled) {
            if (MemKb->errorPlayed) {
                return;
            }
            DWCi_SNDlPlay(9);
            MemKb->errorPlayed = TRUE;
            return;
        }
        MemKb->key = KEY_BACKSPACE;
    } else if (DWCi_IPTlCheckRelease(2)) {
        MemKb->errorPlayed = FALSE;
    }
    if (DWCi_IPTlCheckTrigger(0x400)) {
        pushCaps();
    }
    if (DWCi_IPTlCheckTrigger(0x800)) {
        pushShift();
    }
}

/* 0x02230D20 disp: moves a row, or with row 4 the two buttons, to y */
void keyboard_disp(s32 mode, s32 row, s32 y)
{
    const u8 charCounts[5] = { 12, 12, 12, 11, 0 };
    const u8 specialCounts[5] = { 1, 1, 1, 1, 0 };
    const u8 buttonCounts[5] = { 0, 0, 0, 0, 2 };
    s32 index;
    s32 i;
    s32 special;

    index = row * 12;
    for (i = 0; i < charCounts[row]; i++, index++) {
        Ov03SetObjEffect(MemKb->charOams[index], 0, 0);
        Ov03SetObjPosition(MemKb->charOams[index], keyboard_C_KEY[index].x, y);
    }
    if (row < 4) {
        DWCi_FNTlDisp(MemKb->labels[mode][row], keyboard_C_KEY[row * 12].x, y, MemKb->labelCells[row], 2);
    }
    special = FX_ModS32(row + 3, 4);
    for (i = 0; i < specialCounts[row]; i++) {
        Ov03SetObjEffect(MemKb->specialOams[special], 0, 0);
        Ov03SetObjPosition(MemKb->specialOams[special], keyboard_C_SKEY[special].x, y);
    }
    for (i = 0; i < buttonCounts[row]; i++) {
        DWCi_CELLlSetEffect(MemKb->buttons[i], -1, 0, 0);
        DWCi_CELLlSetPosition(MemKb->buttons[i], -1, keyboard_C_BTN[i].x, y);
    }
}

/* 0x02230C94 changePage */
void changePage(s32 mode)
{
    s32 i;
    s32 capitals = FALSE;
    s32 shift = FALSE;

    MemKb->mode = mode;
    for (i = 0; i < 4; i++) {
        keyboard_disp(mode, i, keyboard_C_KEY[i * 12].y);
    }
    if (mode == MODE_CAPITALS) {
        capitals = TRUE;
    } else if (mode == MODE_SHIFTED) {
        shift = TRUE;
    }
    keyboard_changeColor(FIRST_SPECIAL, capitals);
    keyboard_changeColor(FIRST_SPECIAL + 1, shift);
}

/* 0x02230BB8 changeColor */
void keyboard_changeColor(s32 key, s32 pressed)
{
    if (key < 0) {
        return;
    }
    if (key < CHAR_KEYS) {
        Ov03SetObjMode(MemKb->charOams[key], 0, keyboard_CL_KEY[pressed]);
    } else if (key - FIRST_SPECIAL < SPECIAL_KEYS) {
        Ov03SetObjMode(MemKb->specialOams[key - FIRST_SPECIAL], 0, keyboard_CL_KEY[pressed]);
    } else {
        DWCi_CELLlSetPalette(MemKb->buttons[key - FIRST_BUTTON], -1, 0, keyboard_CL_BTN[pressed]);
    }
}

/* 0x02230ADC dispFocus: each kind of key has a cursor of its own */
void keyboard_dispFocus(void)
{
    s32 cell;

    switch (MemKb->cursorPos) {
    case FIRST_SPECIAL:
        cell = 0x42;
        break;
    case FIRST_SPECIAL + 1:
        cell = 0x41;
        break;
    case FIRST_SPECIAL + 2:
        cell = 0x43;
        break;
    case FIRST_SPECIAL + 3:
        cell = 0x41;
        break;
    case FIRST_BUTTON:
    case FIRST_BUTTON + 1:
        cell = 0x45;
        break;
    default:
        cell = 0x40;
        break;
    }
    DWCi_CEINlSet(0, cell, DWCi_CELLlGetObj(MemKb->cursor, 0));
    DWCi_CELLlSetPriority(MemKb->cursor, -1, 2);
    DWCi_CELLlSetPosition(MemKb->cursor, -1, keyboard_C_FOCUS[MemKb->cursorPos].x,
                       keyboard_C_FOCUS[MemKb->cursorPos].y);
}

/* The key the cursor moves to from each key: left, up, right, down; below 0: it depends on the key the cursor came from.
 * It stands here, as in the public version, because the compiler lists it behind the tables of disp. */
/* 0x0224FA28 */
const s8 keyboard_MOVE_TBL[FIRST_BUTTON + 2][4] = {
    { 50, 51, 1, 47 },  { 0, 51, 2, 12 },   { 1, 51, 3, 13 },   { 2, 51, 4, 14 },   { 3, 51, 5, 15 },   { 4, 51, 6, 16 },
    { 5, 52, 7, 17 },   { 6, 52, 8, 18 },   { 7, 52, 9, 19 },   { 8, 52, 10, 20 },  { 9, 52, 11, 21 },  { 10, 52, 50, 22 },
    { 47, 1, 13, 24 },  { 12, 2, 14, 25 },  { 13, 3, 15, 26 },  { 14, 4, 16, 27 },  { 15, 5, 17, 28 },  { 16, 6, 18, 29 },
    { 17, 7, 19, 30 },  { 18, 8, 20, 31 },  { 19, 9, 21, 32 },  { 20, 10, 22, 33 }, { 21, 11, 23, 34 }, { 22, 50, 47, 35 },
    { 48, 12, 25, 36 }, { 24, 13, 26, 37 }, { 25, 14, 27, 38 }, { 26, 15, 28, 39 }, { 27, 16, 29, 40 }, { 28, 17, 30, 41 },
    { 29, 18, 31, 42 }, { 30, 19, 32, 43 }, { 31, 20, 33, 44 }, { 32, 21, 34, 45 }, { 33, 22, 35, 46 }, { 34, 23, 48, 46 },
    { 49, 24, 37, 51 }, { 36, 25, 38, 51 }, { 37, 26, 39, 51 }, { 38, 27, 40, 51 }, { 39, 28, 41, 51 }, { 40, 29, 42, 52 },
    { 41, 30, 43, 52 }, { 42, 31, 44, 52 }, { 43, 32, 45, 52 }, { 44, 33, 46, 52 }, { 45, -1, 49, 52 }, { 23, 0, 12, 48 },
    { 35, 47, 24, 49 }, { 46, 48, 36, 51 }, { 11, 52, 0, 23 },  { 52, -2, 52, -4 }, { 51, -3, 51, -5 },
};

/* 0x02230658 moveFocus: the way over the wide keys at the bottom goes back to the column the cursor came from */
void keyboard_moveFocus(s32 direction)
{
    s8 previous = MemKb->cursorPos;
    s8 next;

    MemKb->cursorPos = keyboard_MOVE_TBL[previous][direction];
    next = MemKb->cursorPos;
    if (next == 46 && direction == 3) {
        MemKb->lastPos = previous;
    } else if (next == FIRST_BUTTON && (direction == 1 || direction == 3)) {
        MemKb->lastPos = previous;
    } else if (next == FIRST_BUTTON + 1 && (direction == 1 || direction == 3)) {
        if (previous != 46) {
            MemKb->lastPos = previous;
        }
    } else if (next == -1) {
        if (MemKb->lastPos == 35 || MemKb->lastPos == 50) {
            MemKb->cursorPos = 35;
        } else {
            MemKb->cursorPos = 34;
        }
    } else if (next == -2) {
        switch (MemKb->lastPos) {
        case 0:
        case 49:
            MemKb->cursorPos = 49;
            break;
        case 1:
        case 36:
            MemKb->cursorPos = 36;
            break;
        case 3:
        case 38:
            MemKb->cursorPos = 38;
            break;
        case 4:
        case 39:
            MemKb->cursorPos = 39;
            break;
        case 5:
        case 40:
            MemKb->cursorPos = 40;
            break;
        default:
            MemKb->cursorPos = 37;
            break;
        }
    } else if (next == -3) {
        switch (MemKb->lastPos) {
        case 6:
        case 41:
            MemKb->cursorPos = 41;
            break;
        case 7:
        case 42:
            MemKb->cursorPos = 42;
            break;
        case 9:
        case 44:
            MemKb->cursorPos = 44;
            break;
        case 10:
        case 45:
            MemKb->cursorPos = 45;
            break;
        case 11:
        case 34:
        case 35:
        case 50:
            MemKb->cursorPos = 46;
            break;
        default:
            MemKb->cursorPos = 43;
            break;
        }
    } else if (next == -4) {
        switch (MemKb->lastPos) {
        case 0:
        case 49:
            MemKb->cursorPos = 0;
            break;
        case 1:
        case 36:
            MemKb->cursorPos = 1;
            break;
        case 3:
        case 38:
            MemKb->cursorPos = 3;
            break;
        case 4:
        case 39:
            MemKb->cursorPos = 4;
            break;
        case 5:
        case 40:
            MemKb->cursorPos = 5;
            break;
        default:
            MemKb->cursorPos = 2;
            break;
        }
    } else if (next == -5) {
        switch (MemKb->lastPos) {
        case 6:
        case 41:
            MemKb->cursorPos = 6;
            break;
        case 7:
        case 42:
            MemKb->cursorPos = 7;
            break;
        case 9:
        case 44:
            MemKb->cursorPos = 9;
            break;
        case 10:
        case 45:
            MemKb->cursorPos = 10;
            break;
        case 11:
        case 34:
            MemKb->cursorPos = 11;
            break;
        case 35:
        case 50:
            MemKb->cursorPos = 50;
            break;
        default:
            MemKb->cursorPos = 8;
            break;
        }
    }
    keyboard_dispFocus();
    DWCi_SNDlPlay(8);
}

/* 0x022305CC taskEnd0: the buttons slide out first */
void keyboard_taskEnd0(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    Ov03GetObjPosition(DWCi_CELLlGetObj(MemKb->buttons[0], 0), (u32 *)&x, (u32 *)&y);
    y += 12;
    keyboard_disp(MemKb->mode, 4, y);
    if (y >= 192) {
        DWCi_TSKlChangeFunc(task, keyboard_taskEnd1);
    }
}

/* 0x02230550 taskEnd1 */
void keyboard_taskEnd1(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    Ov03GetObjPosition(MemKb->charOams[36], (u32 *)&x, (u32 *)&y);
    y += 12;
    keyboard_disp(MemKb->mode, 3, y);
    if (y >= 192) {
        DWCi_TSKlChangeFunc(task, keyboard_taskEnd2);
    }
}

/* 0x022304D4 taskEnd2 */
void keyboard_taskEnd2(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    Ov03GetObjPosition(MemKb->charOams[24], (u32 *)&x, (u32 *)&y);
    y += 12;
    keyboard_disp(MemKb->mode, 2, y);
    if (y >= 192) {
        DWCi_TSKlChangeFunc(task, keyboard_taskEnd3);
    }
}

/* 0x02230458 taskEnd3 */
void keyboard_taskEnd3(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    Ov03GetObjPosition(MemKb->charOams[12], (u32 *)&x, (u32 *)&y);
    y += 12;
    keyboard_disp(MemKb->mode, 1, y);
    if (y >= 192) {
        DWCi_TSKlChangeFunc(task, keyboard_taskEnd4);
    }
}

/* 0x022303DC taskEnd4 */
void keyboard_taskEnd4(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    Ov03GetObjPosition(MemKb->charOams[0], (u32 *)&x, (u32 *)&y);
    y += 12;
    keyboard_disp(MemKb->mode, 0, y);
    if (y >= 192) {
        DWCi_TSKlChangeFunc(task, keyboard_taskEnd5);
    }
}

/* 0x022302FC taskEnd5 */
void keyboard_taskEnd5(Ov03Task *task, void *arg)
{
    s32 i;
    s32 j;

    DWCi_TSKlDelete(0, task);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            DWCi_FNTlDelete(MemKb->labels[i][j]);
            if (i == 0) {
                DWCi_CELLlDelete(MemKb->labelCells[j]);
            }
        }
    }
    for (i = 0; i < 2; i++) {
        DWCi_CELLlDelete(MemKb->buttons[i]);
    }
    for (i = 0; i < SPECIAL_KEYS; i++) {
        DWCi_OBJlDelete(MemKb->specialOams[i]);
    }
    for (i = 0; i < CHAR_KEYS; i++) {
        DWCi_OBJlDelete(MemKb->charOams[i]);
    }
    DWCi_HEAPlFree_(&MemKb);
}
