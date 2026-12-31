/* ov03_022302fc: the keyboard of the Wi-Fi setup screen (keyboard.c of Nintendo's DWC utility). Our own C.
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

void func_ov03_022302FC(Ov03Task *task, void *arg);
void func_ov03_022303DC(Ov03Task *task, void *arg);
void func_ov03_02230458(Ov03Task *task, void *arg);
void func_ov03_022304D4(Ov03Task *task, void *arg);
void func_ov03_02230550(Ov03Task *task, void *arg);
void func_ov03_022305CC(Ov03Task *task, void *arg);
void func_ov03_02230658(s32 direction);
void func_ov03_02230ADC(void);
void func_ov03_02230BB8(s32 key, s32 pressed);
void func_ov03_02230C94(s32 mode);
void func_ov03_02230D20(s32 mode, s32 row, s32 y);
void func_ov03_02230FCC(void);
void func_ov03_022311F8(s32 key);
void func_ov03_0223124C(void);
void func_ov03_02231450(void);
void func_ov03_02231488(void);
void func_ov03_022314C0(void);
void func_ov03_022317A8(void);
void func_ov03_02231990(Ov03Task *task, void *arg);
void func_ov03_022319B0(Ov03Task *task, void *arg);
void func_ov03_02231A4C(Ov03Task *task, void *arg);
void func_ov03_02231AFC(Ov03Task *task, void *arg);
void func_ov03_02231BAC(Ov03Task *task, void *arg);
void func_ov03_02231C5C(Ov03Task *task, void *arg);

/* The order of the tables is that of the public version except for data_0224F840 and data_0224F868 (cells and codes of the special
 * keys), which stand with the two other tables of the special keys. Their place was found by a script that tried orders in the
 * size-sort model, so it is not proven to be the original order. Allowed by the owner for this file only. */
const u8 data_0224F834[2] = { 4, 5 }; /* the palettes of a button, normal and pressed */
const u8 data_0224F838[2] = { 0x3c, 0x3d }; /* the cells of the buttons */
const u8 data_0224F830[2] = { 2, 3 }; /* the palettes of a key */
const u8 data_0224F83C[3] = { KEY_CANCEL, KEY_CONFIRM, KEY_NONE }; /* the codes of the buttons */
const Ov03Point data_0224F84C = { 17, 18 }; /* the size of a character key */
const Ov03Point data_0224F844 = { 28, 2 }; /* the size of a row's labels in characters */
const Ov03Point data_0224F848 = { 120, 18 }; /* the size of a button */
const Ov03Point data_0224F870[2] = { { 4, 170 }, { 132, 170 } }; /* the buttons */
/* the places of the character keys */
const Ov03Point data_0224F898[CHAR_KEYS] = {
    { 4, 81 },    { 22, 81 },   { 40, 81 },   { 58, 81 },   { 76, 81 },   { 94, 81 },   { 112, 81 },  { 130, 81 },
    { 148, 81 },  { 166, 81 },  { 184, 81 },  { 202, 81 },  { 32, 103 },  { 50, 103 },  { 68, 103 },  { 86, 103 },
    { 104, 103 }, { 122, 103 }, { 140, 103 }, { 158, 103 }, { 176, 103 }, { 194, 103 }, { 212, 103 }, { 230, 103 },
    { 37, 125 },  { 55, 125 },  { 73, 125 },  { 91, 125 },  { 109, 125 }, { 127, 125 }, { 145, 125 }, { 163, 125 },
    { 181, 125 }, { 199, 125 }, { 217, 125 }, { 235, 125 }, { 45, 147 },  { 63, 147 },  { 81, 147 },  { 99, 147 },
    { 117, 147 }, { 135, 147 }, { 153, 147 }, { 171, 147 }, { 189, 147 }, { 207, 147 }, { 225, 147 },
};
/* the places of the cursor on each key */
const Ov03Point data_0224F954[FIRST_BUTTON + 2] = {
    { 2, 79 },    { 20, 79 },   { 38, 79 },   { 56, 79 },   { 74, 79 },   { 92, 79 },   { 110, 79 },  { 128, 79 },
    { 146, 79 },  { 164, 79 },  { 182, 79 },  { 200, 79 },  { 30, 101 },  { 48, 101 },  { 66, 101 },  { 84, 101 },
    { 102, 101 }, { 120, 101 }, { 138, 101 }, { 156, 101 }, { 174, 101 }, { 192, 101 }, { 210, 101 }, { 228, 101 },
    { 35, 123 },  { 53, 123 },  { 71, 123 },  { 89, 123 },  { 107, 123 }, { 125, 123 }, { 143, 123 }, { 161, 123 },
    { 179, 123 }, { 197, 123 }, { 215, 123 }, { 233, 123 }, { 43, 145 },  { 61, 145 },  { 79, 145 },  { 97, 145 },
    { 115, 145 }, { 133, 145 }, { 151, 145 }, { 169, 145 }, { 187, 145 }, { 205, 145 }, { 223, 145 }, { 2, 101 },
    { 2, 123 },   { 2, 145 },   { 218, 79 },  { 2, 168 },   { 130, 168 },
};
const u8 data_0224F840[SPECIAL_KEYS] = { 0x3a, 0x3b, 0x35, 0x39 }; /* the cells of the special keys */
const u8 data_0224F868[SPECIAL_KEYS + 1] = { 0xff, 0xff, ' ', KEY_BACKSPACE, KEY_NONE }; /* the codes of the special keys */
/* the codes and the labels of the character keys in each mode */
char *data_02250664[3] = {
    "1234567890-=qwertyuiop[]asdfghjkl;'`zxcvbnm,./\\",
    "!@#$%^&*()_+QWERTYUIOP{}ASDFGHJKL:\"~ZXCVBNM<>?|",
    "1234567890-=QWERTYUIOP[]ASDFGHJKL;'`ZXCVBNM,./\\",
};
u16 *data_02250670[3] = {
    L"1234567890-=qwertyuiop[]asdfghjkl;'`zxcvbnm,./\\ ",
    L"!@#$%^&*()_+QWERTYUIOP{}ASDFGHJKL:\"~ZXCVBNM<>?| ",
    L"1234567890-=QWERTYUIOP[]ASDFGHJKL;'`ZXCVBNM,./\\ ",
};
s32 data_0225067C[SPECIAL_KEYS] = { 0, 0, 0, 2 }; /* the sound of each special key */
const Ov03Point data_0224F878[SPECIAL_KEYS] = { { 4, 103 }, { 4, 125 }, { 4, 147 }, { 220, 81 } }; /* the special keys */
const Ov03Point data_0224F888[SPECIAL_KEYS] = { { 27, 18 }, { 32, 18 }, { 40, 18 }, { 32, 18 } }; /* their sizes */
Ov03Keyboard *data_02253A3C;

/* 0x02231DA0 DWCi_KBlInit */
void func_ov03_02231DA0(void)
{
    u16 rect[4] = { 0, 0, 0, 0 };
    s32 objCount;
    u16 label[2];
    s32 i;
    s32 n;
    s32 j;
    s32 k;

    rect[2] = data_0224F84C.x;
    rect[3] = data_0224F84C.y;
    data_02253A3C = func_ov03_0224BB24(sizeof(Ov03Keyboard), 4);
    data_02253A3C->key = KEY_IDLE;
    data_02253A3C->cursorPos = 0;
    data_02253A3C->backspaceEnabled = TRUE;
    data_02253A3C->charsEnabled = TRUE;
    for (i = 0; i < CHAR_KEYS; i++) {
        data_02253A3C->charOams[i] = func_ov03_0224A998(0, 0x34);
        Ov03SetObjEffect(data_02253A3C->charOams[i], 0x200, 0);
        Ov03SetObjPriority(data_02253A3C->charOams[i], 3);
    }
    for (i = 0; i < SPECIAL_KEYS; i++) {
        data_02253A3C->specialOams[i] = func_ov03_0224A998(0, data_0224F840[i]);
        Ov03SetObjEffect(data_02253A3C->specialOams[i], 0x200, 0);
        Ov03SetObjPriority(data_02253A3C->specialOams[i], 3);
    }
    for (i = 0; i < 2; i++) {
        data_02253A3C->buttons[i] = func_ov03_0224A950(0, data_0224F838[i], 1);
        func_ov03_0224A560(data_02253A3C->buttons[i], -1, 0x200, 0);
        func_ov03_0224A358(data_02253A3C->buttons[i], -1, 3);
    }
    label[1] = 0;
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            Ov03Text *text = func_ov03_0224B4E8(0, data_0224F844.x, data_0224F844.y, 0, &objCount, 0);

            data_02253A3C->labels[i][j] = text;
            n = j * 12;
            rect[0] = 0;
            for (k = 0; k < 12; k++, rect[0] += 18, n++) {
                label[0] = data_02250670[i][n];
                func_ov03_0224B034(data_02253A3C->labels[i][j], rect[0], rect[1], rect[2], rect[3], 2, 0x480, label);
            }
            if (i == 0) {
                data_02253A3C->labelCells[j] = func_ov03_0224A6B8(0, objCount, 1);
            }
        }
    }
    data_02253A3C->cursor = func_ov03_0224A950(0, 0x40, 1);
    func_ov03_0224A560(data_02253A3C->cursor, -1, 0x200, 0);
    func_ov03_0224A358(data_02253A3C->cursor, -1, 2);
    data_02253A3C->task = func_ov03_0224CD08(0, func_ov03_02231C5C, 0, 120);
    func_ov03_02230D20(data_02253A3C->mode, 0, 192);
}

/* 0x02231D64 DWCi_KBlEnd */
void func_ov03_02231D64(void)
{
    func_ov03_0224A62C(data_02253A3C->cursor);
    func_ov03_0224CC74(data_02253A3C->task, func_ov03_022305CC);
}

/* 0x02231D50 DWCi_KBlGet */
u8 func_ov03_02231D50(void)
{
    return data_02253A3C->key;
}

/* 0x02231D3C DWCi_KBlSetErase */
void func_ov03_02231D3C(u8 enabled)
{
    data_02253A3C->backspaceEnabled = enabled;
}

/* 0x02231D28 DWCi_KBlSetInput */
void func_ov03_02231D28(u8 enabled)
{
    data_02253A3C->charsEnabled = enabled;
}

/* 0x02231D0C DWCi_KBlIsInit */
BOOL func_ov03_02231D0C(void)
{
    return data_02253A3C != 0;
}

/* 0x02231C5C taskStart0: the first row slides in */
void func_ov03_02231C5C(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    Ov03GetObjPosition(data_02253A3C->charOams[0], (u32 *)&x, (u32 *)&y);
    y -= 12;
    if (y > data_0224F898[0].y) {
        func_ov03_02230D20(data_02253A3C->mode, 0, y);
        return;
    }
    func_ov03_02230D20(data_02253A3C->mode, 0, data_0224F898[0].y);
    func_ov03_02230D20(data_02253A3C->mode, 1, 192);
    func_ov03_0224CC74(task, func_ov03_02231BAC);
}

/* 0x02231BAC taskStart1 */
void func_ov03_02231BAC(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    Ov03GetObjPosition(data_02253A3C->charOams[12], (u32 *)&x, (u32 *)&y);
    y -= 12;
    if (y > data_0224F898[12].y) {
        func_ov03_02230D20(data_02253A3C->mode, 1, y);
        return;
    }
    func_ov03_02230D20(data_02253A3C->mode, 1, data_0224F898[12].y);
    func_ov03_02230D20(data_02253A3C->mode, 2, 192);
    func_ov03_0224CC74(task, func_ov03_02231AFC);
}

/* 0x02231AFC taskStart2 */
void func_ov03_02231AFC(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    Ov03GetObjPosition(data_02253A3C->charOams[24], (u32 *)&x, (u32 *)&y);
    y -= 12;
    if (y > data_0224F898[24].y) {
        func_ov03_02230D20(data_02253A3C->mode, 2, y);
        return;
    }
    func_ov03_02230D20(data_02253A3C->mode, 2, data_0224F898[24].y);
    func_ov03_02230D20(data_02253A3C->mode, 3, 192);
    func_ov03_0224CC74(task, func_ov03_02231A4C);
}

/* 0x02231A4C taskStart3 */
void func_ov03_02231A4C(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    Ov03GetObjPosition(data_02253A3C->charOams[36], (u32 *)&x, (u32 *)&y);
    y -= 12;
    if (y > data_0224F898[36].y) {
        func_ov03_02230D20(data_02253A3C->mode, 3, y);
        return;
    }
    func_ov03_02230D20(data_02253A3C->mode, 3, data_0224F898[36].y);
    func_ov03_02230D20(data_02253A3C->mode, 4, 192);
    func_ov03_0224CC74(task, func_ov03_022319B0);
}

/* 0x022319B0 taskStart4: the two buttons */
void func_ov03_022319B0(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    func_ov03_0224A320(data_02253A3C->buttons[0], 0, &x, &y);
    y -= 12;
    if (y > data_0224F870[0].y) {
        func_ov03_02230D20(data_02253A3C->mode, 4, y);
        return;
    }
    func_ov03_02230D20(data_02253A3C->mode, 4, data_0224F870[0].y);
    func_ov03_02230ADC();
    func_ov03_0224CC74(task, func_ov03_02231990);
}

/* 0x02231990 taskMain */
void func_ov03_02231990(Ov03Task *task, void *arg)
{
    func_ov03_022317A8();
    func_ov03_022314C0();
    func_ov03_0223124C();
    func_ov03_02230FCC();
}

/* 0x022317A8 touchTriger: the key on which a touch starts */
void func_ov03_022317A8(void)
{
    Ov03Rect rect;
    s32 i;

    if (!func_ov03_0224BDF8(&data_0225027C)) {
        return;
    }
    data_02253A3C->touched = -1;
    for (i = 0; i < CHAR_KEYS; i++) {
        func_ov03_0224B6B8(&data_0224F898[i], &data_0224F84C, &rect);
        if (func_ov03_0224BDF8(&rect)) {
            if (!data_02253A3C->charsEnabled) {
                func_ov03_02244D90(9);
                return;
            }
            func_ov03_02244D90(0);
            data_02253A3C->touched = i;
            return;
        }
    }
    for (i = 0; i < SPECIAL_KEYS; i++) {
        func_ov03_0224B6B8(&data_0224F878[i], &data_0224F888[i], &rect);
        if (func_ov03_0224BDF8(&rect)) {
            if ((i == 3 && !data_02253A3C->backspaceEnabled) || (i == 2 && !data_02253A3C->charsEnabled)) {
                func_ov03_02244D90(9);
                return;
            }
            func_ov03_02244D90(data_0225067C[i]);
            data_02253A3C->touched = i + FIRST_SPECIAL;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        func_ov03_0224B6B8(&data_0224F870[i], &data_0224F848, &rect);
        if (func_ov03_0224BDF8(&rect)) {
            func_ov03_02244D90(0);
            data_02253A3C->touched = i + FIRST_BUTTON;
            return;
        }
    }
}

/* 0x022314C0 touchRelease: a key counts when the touch ends where it started */
void func_ov03_022314C0(void)
{
    Ov03Rect rect;
    s32 i;

    data_02253A3C->key = KEY_NONE;
    if (!func_ov03_0224BD20(&data_0225027C)) {
        return;
    }
    for (i = 0; i < CHAR_KEYS; i++) {
        func_ov03_0224B6B8(&data_0224F898[i], &data_0224F84C, &rect);
        if (func_ov03_0224BD20(&rect)) {
            if (data_02253A3C->touched != i) {
                return;
            }
            data_02253A3C->key = data_02250664[data_02253A3C->mode][i];
            if (data_02253A3C->mode == MODE_SHIFTED) {
                func_ov03_02230C94(MODE_LOWER);
            }
            data_02253A3C->cursorPos = i;
            func_ov03_02230ADC();
            return;
        }
    }
    for (i = 2; i < SPECIAL_KEYS; i++) {
        func_ov03_0224B6B8(&data_0224F878[i], &data_0224F888[i], &rect);
        if (func_ov03_0224BD20(&rect)) {
            if (data_02253A3C->touched != i + FIRST_SPECIAL) {
                return;
            }
            data_02253A3C->key = data_0224F868[i];
            if (data_02253A3C->mode == MODE_SHIFTED) {
                func_ov03_02230C94(MODE_LOWER);
            }
            data_02253A3C->cursorPos = i + FIRST_SPECIAL;
            func_ov03_02230ADC();
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        func_ov03_0224B6B8(&data_0224F870[i], &data_0224F848, &rect);
        if (func_ov03_0224BD20(&rect)) {
            if (data_02253A3C->touched != i + FIRST_BUTTON) {
                return;
            }
            data_02253A3C->key = data_0224F83C[i];
            data_02253A3C->cursorPos = i + FIRST_BUTTON;
            func_ov03_02230ADC();
            return;
        }
    }
    func_ov03_0224B6B8(&data_0224F878[0], &data_0224F888[0], &rect);
    if (func_ov03_0224BD20(&rect)) {
        if (data_02253A3C->touched == FIRST_SPECIAL) {
            func_ov03_02231488();
            data_02253A3C->cursorPos = FIRST_SPECIAL;
            func_ov03_02230ADC();
            return;
        }
    } else {
        func_ov03_0224B6B8(&data_0224F878[1], &data_0224F888[1], &rect);
        if (func_ov03_0224BD20(&rect) && data_02253A3C->touched == FIRST_SPECIAL + 1) {
            func_ov03_02231450();
            data_02253A3C->cursorPos = FIRST_SPECIAL + 1;
            func_ov03_02230ADC();
        }
    }
}

/* 0x02231488 pushCaps */
void func_ov03_02231488(void)
{
    func_ov03_02230C94(data_02253A3C->mode == MODE_CAPITALS ? MODE_LOWER : MODE_CAPITALS);
    func_ov03_02244D90(1);
}

/* 0x02231450 pushShift */
void func_ov03_02231450(void)
{
    func_ov03_02230C94(data_02253A3C->mode != MODE_SHIFTED ? MODE_SHIFTED : MODE_LOWER);
    func_ov03_02244D90(1);
}

/* 0x0223124C touch: draws the key under the pen as pressed; the backspace repeats while it is held */
void func_ov03_0223124C(void)
{
    Ov03Rect rect;
    s32 i;

    if (!func_ov03_0224BE64(&data_0225027C)) {
        goto release;
    }
    for (i = 0; i < CHAR_KEYS; i++) {
        func_ov03_0224B6B8(&data_0224F898[i], &data_0224F84C, &rect);
        if (func_ov03_0224BE64(&rect)) {
            if (data_02253A3C->touched != i) {
                goto release;
            }
            func_ov03_022311F8(i);
            goto clear;
        }
    }
    for (i = 2; i < SPECIAL_KEYS; i++) {
        func_ov03_0224B6B8(&data_0224F878[i], &data_0224F888[i], &rect);
        if (func_ov03_0224BE64(&rect)) {
            if (data_02253A3C->touched != i + FIRST_SPECIAL) {
                goto release;
            }
            func_ov03_022311F8(i + FIRST_SPECIAL);
            if (i != 3) {
                return;
            }
            data_02253A3C->repeat++;
            if (data_02253A3C->repeat < 40) {
                return;
            }
            if (!data_02253A3C->backspaceEnabled) {
                func_ov03_02244D90(9);
                data_02253A3C->touched = -1;
                return;
            }
            data_02253A3C->key = KEY_BACKSPACE;
            data_02253A3C->repeat -= 7;
            return;
        }
    }
    for (i = 0; i < 2; i++) {
        func_ov03_0224B6B8(&data_0224F870[i], &data_0224F848, &rect);
        if (func_ov03_0224BE64(&rect)) {
            if (data_02253A3C->touched != i + FIRST_BUTTON) {
                goto release;
            }
            func_ov03_022311F8(i + FIRST_BUTTON);
            goto clear;
        }
    }
release:
    func_ov03_022311F8(-1);
clear:
    data_02253A3C->repeat = 0;
}

/* 0x022311F8 exchangeBack */
void func_ov03_022311F8(s32 key)
{
    if (key != data_02253A3C->pressed) {
        func_ov03_02230BB8(key, 1);
        func_ov03_02230BB8(data_02253A3C->pressed, 0);
        data_02253A3C->pressed = key;
    }
}

/* 0x02230FCC key: the cross moves the cursor, A presses its key, B is the backspace, X the capitals and Y the shift key */
void func_ov03_02230FCC(void)
{
    s32 key;

    if (func_ov03_0224BEF4(0x20)) {
        func_ov03_02230658(0);
    }
    if (func_ov03_0224BEF4(0x40)) {
        func_ov03_02230658(1);
    }
    if (func_ov03_0224BEF4(0x10)) {
        func_ov03_02230658(2);
    }
    if (func_ov03_0224BEF4(0x80)) {
        func_ov03_02230658(3);
    }
    if (func_ov03_0224BF18(1)) {
        key = data_02253A3C->cursorPos;
        if (key < CHAR_KEYS) {
            if (!data_02253A3C->charsEnabled) {
                func_ov03_02244D90(9);
                return;
            }
            data_02253A3C->key = data_02250664[data_02253A3C->mode][key];
            if (data_02253A3C->mode != MODE_SHIFTED) {
                return;
            }
            func_ov03_02230C94(MODE_LOWER);
            return;
        }
        if (key - FIRST_SPECIAL < SPECIAL_KEYS) {
            switch (key - FIRST_SPECIAL) {
            case 0:
                func_ov03_02231488();
                return;
            case 1:
                func_ov03_02231450();
                return;
            case 2:
                if (!data_02253A3C->charsEnabled) {
                    func_ov03_02244D90(9);
                    return;
                }
                break;
            case 3:
                if (!data_02253A3C->backspaceEnabled) {
                    func_ov03_02244D90(9);
                    return;
                }
                break;
            }
            if (data_02253A3C->mode == MODE_SHIFTED) {
                func_ov03_02230C94(MODE_LOWER);
            }
            data_02253A3C->key = data_0224F868[key - FIRST_SPECIAL];
            return;
        }
        data_02253A3C->key = data_0224F83C[key - FIRST_BUTTON];
    }
    if (func_ov03_0224BEF4(2)) {
        if (!data_02253A3C->backspaceEnabled) {
            if (data_02253A3C->errorPlayed) {
                return;
            }
            func_ov03_02244D90(9);
            data_02253A3C->errorPlayed = TRUE;
            return;
        }
        data_02253A3C->key = KEY_BACKSPACE;
    } else if (func_ov03_0224BED0(2)) {
        data_02253A3C->errorPlayed = FALSE;
    }
    if (func_ov03_0224BF18(0x400)) {
        func_ov03_02231488();
    }
    if (func_ov03_0224BF18(0x800)) {
        func_ov03_02231450();
    }
}

/* 0x02230D20 disp: moves a row, or with row 4 the two buttons, to y */
void func_ov03_02230D20(s32 mode, s32 row, s32 y)
{
    const u8 charCounts[5] = { 12, 12, 12, 11, 0 };
    const u8 specialCounts[5] = { 1, 1, 1, 1, 0 };
    const u8 buttonCounts[5] = { 0, 0, 0, 0, 2 };
    s32 index;
    s32 i;
    s32 special;

    index = row * 12;
    for (i = 0; i < charCounts[row]; i++, index++) {
        Ov03SetObjEffect(data_02253A3C->charOams[index], 0, 0);
        Ov03SetObjPosition(data_02253A3C->charOams[index], data_0224F898[index].x, y);
    }
    if (row < 4) {
        func_ov03_0224AF84(data_02253A3C->labels[mode][row], data_0224F898[row * 12].x, y, data_02253A3C->labelCells[row], 2);
    }
    special = sub_02000d40(row + 3, 4);
    for (i = 0; i < specialCounts[row]; i++) {
        Ov03SetObjEffect(data_02253A3C->specialOams[special], 0, 0);
        Ov03SetObjPosition(data_02253A3C->specialOams[special], data_0224F878[special].x, y);
    }
    for (i = 0; i < buttonCounts[row]; i++) {
        func_ov03_0224A560(data_02253A3C->buttons[i], -1, 0, 0);
        func_ov03_0224A3CC(data_02253A3C->buttons[i], -1, data_0224F870[i].x, y);
    }
}

/* 0x02230C94 changePage */
void func_ov03_02230C94(s32 mode)
{
    s32 i;
    s32 capitals = FALSE;
    s32 shift = FALSE;

    data_02253A3C->mode = mode;
    for (i = 0; i < 4; i++) {
        func_ov03_02230D20(mode, i, data_0224F898[i * 12].y);
    }
    if (mode == MODE_CAPITALS) {
        capitals = TRUE;
    } else if (mode == MODE_SHIFTED) {
        shift = TRUE;
    }
    func_ov03_02230BB8(FIRST_SPECIAL, capitals);
    func_ov03_02230BB8(FIRST_SPECIAL + 1, shift);
}

/* 0x02230BB8 changeColor */
void func_ov03_02230BB8(s32 key, s32 pressed)
{
    if (key < 0) {
        return;
    }
    if (key < CHAR_KEYS) {
        Ov03SetObjMode(data_02253A3C->charOams[key], 0, data_0224F830[pressed]);
    } else if (key - FIRST_SPECIAL < SPECIAL_KEYS) {
        Ov03SetObjMode(data_02253A3C->specialOams[key - FIRST_SPECIAL], 0, data_0224F830[pressed]);
    } else {
        func_ov03_0224A4D8(data_02253A3C->buttons[key - FIRST_BUTTON], -1, 0, data_0224F834[pressed]);
    }
}

/* 0x02230ADC dispFocus: each kind of key has a cursor of its own */
void func_ov03_02230ADC(void)
{
    s32 cell;

    switch (data_02253A3C->cursorPos) {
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
    func_ov03_0224A9D0(0, cell, func_ov03_0224A620(data_02253A3C->cursor, 0));
    func_ov03_0224A358(data_02253A3C->cursor, -1, 2);
    func_ov03_0224A3CC(data_02253A3C->cursor, -1, data_0224F954[data_02253A3C->cursorPos].x,
                       data_0224F954[data_02253A3C->cursorPos].y);
}

/* The key the cursor moves to from each key: left, up, right, down; below 0: it depends on the key the cursor came from.
 * It stands here, as in the public version, because the compiler lists it behind the tables of disp. */
const s8 data_0224FA28[FIRST_BUTTON + 2][4] = {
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
void func_ov03_02230658(s32 direction)
{
    s8 previous = data_02253A3C->cursorPos;
    s8 next;

    data_02253A3C->cursorPos = data_0224FA28[previous][direction];
    next = data_02253A3C->cursorPos;
    if (next == 46 && direction == 3) {
        data_02253A3C->lastPos = previous;
    } else if (next == FIRST_BUTTON && (direction == 1 || direction == 3)) {
        data_02253A3C->lastPos = previous;
    } else if (next == FIRST_BUTTON + 1 && (direction == 1 || direction == 3)) {
        if (previous != 46) {
            data_02253A3C->lastPos = previous;
        }
    } else if (next == -1) {
        if (data_02253A3C->lastPos == 35 || data_02253A3C->lastPos == 50) {
            data_02253A3C->cursorPos = 35;
        } else {
            data_02253A3C->cursorPos = 34;
        }
    } else if (next == -2) {
        switch (data_02253A3C->lastPos) {
        case 0:
        case 49:
            data_02253A3C->cursorPos = 49;
            break;
        case 1:
        case 36:
            data_02253A3C->cursorPos = 36;
            break;
        case 3:
        case 38:
            data_02253A3C->cursorPos = 38;
            break;
        case 4:
        case 39:
            data_02253A3C->cursorPos = 39;
            break;
        case 5:
        case 40:
            data_02253A3C->cursorPos = 40;
            break;
        default:
            data_02253A3C->cursorPos = 37;
            break;
        }
    } else if (next == -3) {
        switch (data_02253A3C->lastPos) {
        case 6:
        case 41:
            data_02253A3C->cursorPos = 41;
            break;
        case 7:
        case 42:
            data_02253A3C->cursorPos = 42;
            break;
        case 9:
        case 44:
            data_02253A3C->cursorPos = 44;
            break;
        case 10:
        case 45:
            data_02253A3C->cursorPos = 45;
            break;
        case 11:
        case 34:
        case 35:
        case 50:
            data_02253A3C->cursorPos = 46;
            break;
        default:
            data_02253A3C->cursorPos = 43;
            break;
        }
    } else if (next == -4) {
        switch (data_02253A3C->lastPos) {
        case 0:
        case 49:
            data_02253A3C->cursorPos = 0;
            break;
        case 1:
        case 36:
            data_02253A3C->cursorPos = 1;
            break;
        case 3:
        case 38:
            data_02253A3C->cursorPos = 3;
            break;
        case 4:
        case 39:
            data_02253A3C->cursorPos = 4;
            break;
        case 5:
        case 40:
            data_02253A3C->cursorPos = 5;
            break;
        default:
            data_02253A3C->cursorPos = 2;
            break;
        }
    } else if (next == -5) {
        switch (data_02253A3C->lastPos) {
        case 6:
        case 41:
            data_02253A3C->cursorPos = 6;
            break;
        case 7:
        case 42:
            data_02253A3C->cursorPos = 7;
            break;
        case 9:
        case 44:
            data_02253A3C->cursorPos = 9;
            break;
        case 10:
        case 45:
            data_02253A3C->cursorPos = 10;
            break;
        case 11:
        case 34:
            data_02253A3C->cursorPos = 11;
            break;
        case 35:
        case 50:
            data_02253A3C->cursorPos = 50;
            break;
        default:
            data_02253A3C->cursorPos = 8;
            break;
        }
    }
    func_ov03_02230ADC();
    func_ov03_02244D90(8);
}

/* 0x022305CC taskEnd0: the buttons slide out first */
void func_ov03_022305CC(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    Ov03GetObjPosition(func_ov03_0224A620(data_02253A3C->buttons[0], 0), (u32 *)&x, (u32 *)&y);
    y += 12;
    func_ov03_02230D20(data_02253A3C->mode, 4, y);
    if (y >= 192) {
        func_ov03_0224CC74(task, func_ov03_02230550);
    }
}

/* 0x02230550 taskEnd1 */
void func_ov03_02230550(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    Ov03GetObjPosition(data_02253A3C->charOams[36], (u32 *)&x, (u32 *)&y);
    y += 12;
    func_ov03_02230D20(data_02253A3C->mode, 3, y);
    if (y >= 192) {
        func_ov03_0224CC74(task, func_ov03_022304D4);
    }
}

/* 0x022304D4 taskEnd2 */
void func_ov03_022304D4(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    Ov03GetObjPosition(data_02253A3C->charOams[24], (u32 *)&x, (u32 *)&y);
    y += 12;
    func_ov03_02230D20(data_02253A3C->mode, 2, y);
    if (y >= 192) {
        func_ov03_0224CC74(task, func_ov03_02230458);
    }
}

/* 0x02230458 taskEnd3 */
void func_ov03_02230458(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    Ov03GetObjPosition(data_02253A3C->charOams[12], (u32 *)&x, (u32 *)&y);
    y += 12;
    func_ov03_02230D20(data_02253A3C->mode, 1, y);
    if (y >= 192) {
        func_ov03_0224CC74(task, func_ov03_022303DC);
    }
}

/* 0x022303DC taskEnd4 */
void func_ov03_022303DC(Ov03Task *task, void *arg)
{
    s32 x;
    s32 y;

    Ov03GetObjPosition(data_02253A3C->charOams[0], (u32 *)&x, (u32 *)&y);
    y += 12;
    func_ov03_02230D20(data_02253A3C->mode, 0, y);
    if (y >= 192) {
        func_ov03_0224CC74(task, func_ov03_022302FC);
    }
}

/* 0x022302FC taskEnd5 */
void func_ov03_022302FC(Ov03Task *task, void *arg)
{
    s32 i;
    s32 j;

    func_ov03_0224CC54(0, task);
    for (i = 0; i < 3; i++) {
        for (j = 0; j < 4; j++) {
            func_ov03_0224B4BC(data_02253A3C->labels[i][j]);
            if (i == 0) {
                func_ov03_0224A62C(data_02253A3C->labelCells[j]);
            }
        }
    }
    for (i = 0; i < 2; i++) {
        func_ov03_0224A62C(data_02253A3C->buttons[i]);
    }
    for (i = 0; i < SPECIAL_KEYS; i++) {
        func_ov03_0224C4B8(data_02253A3C->specialOams[i]);
    }
    for (i = 0; i < CHAR_KEYS; i++) {
        func_ov03_0224C4B8(data_02253A3C->charOams[i]);
    }
    func_ov03_0224BAD4(&data_02253A3C);
}
