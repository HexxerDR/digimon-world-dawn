/* ov03_0223a204: the keyboard screen of the Wi-Fi setup: an SSID or a WEP key of up to 32 characters (scenesetedit32.c of Nintendo's
 * DWC utility). Our own C, but for two functions:
 * Public code: pokebw2, lib/dwcutilui/src/scenesetedit32.c for 0x0223A28C and 0x0223A6CC, with our names.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_f.h"
#include "shared/arm9_lib_g.h"
#include "ov03_util.h"
#include "ov03_w5o15.h"

#define ROW_LENGTH 16
#define MAX_LENGTH (ROW_LENGTH * 2)
#define FONT_SPACE 0xe01d

enum { EDIT_CANCELLED, EDIT_ENTERED, EDIT_INVALID };

typedef struct {
    Ov03Text *text;
    Ov03Oam *cursor; /* 0x04 */
    u8 str[MAX_LENGTH + 1]; /* 0x08 */
    u8 length; /* 0x29 */
    u8 result; /* 0x2a: how the entry ended, then the answer to the question */
} Ov03TextEdit;

Ov03TextEdit *data_02253AD8;

void func_ov03_0223A204(void);
void func_ov03_0223A254(void);
BOOL func_ov03_0223A28C(void);
void func_ov03_0223A428(void);
void func_ov03_0223A4D8(void);
void func_ov03_0223A540(void);
void func_ov03_0223A5BC(void);
void func_ov03_0223A6CC(void);
void func_ov03_0223A7D0(void);
void func_ov03_0223A8A8(void);
void func_ov03_0223A8E4(void);
void func_ov03_0223A908(void);
void func_ov03_0223A90C(void);
void func_ov03_0223AAD0(void);
void func_ov03_0223AAE8(void);
void func_ov03_0223AB14(void);
void func_ov03_0223ABA0(void);
void func_ov03_0223ABFC(void);

/* 0x0223ACD4 DWCi_SceneSetEdit32 */
void func_ov03_0223ACD4(void)
{
    u8 msgIndices[2] = { 0x3e, 0x3d };
    s32 field; /* 0 = SSID, 1 = WEP key */
    s32 fromList; /* the list of the access points asks for it */

    data_02253AD8 = func_ov03_0224BB24(sizeof(Ov03TextEdit), 4);
    func_ov03_02233A88(&field, &fromList);
    if (field == 0) {
        func_ov03_022449D4(data_02253AD8->str);
        data_02253AD8->length = func_ov03_0224C8E8(data_02253AD8->str, MAX_LENGTH);
    }
    func_ov03_0223ABFC();
    func_ov03_02230010(field + 9);
    if (fromList == 1) {
        func_ov03_0222F9DC(0x35, -1, 0);
    } else {
        func_ov03_0222F9DC(msgIndices[field], -1, 0);
    }
    func_ov03_0222FC68(2);
    data_02253AD8->text = func_ov03_0224B334(0, 0);
    data_02253AD8->cursor = func_ov03_0224A998(0, 0x3e);
    Ov03SetObjPriority(data_02253AD8->cursor, 3);
    func_ov03_0223A540();
    func_ov03_0223A5BC();
    func_ov03_02233B00(func_ov03_0223ABA0);
}

/* where the characters are drawn (behind the first function as in the public version: the ROM has the table of its messages first) */
const u8 data_0224FD70[2] = { 32, 49 }; /* y of each row */
const u16 data_0224FD74[2] = { 14, 16 }; /* the size of a character */
const u8 data_0224FD88[ROW_LENGTH] = { 8, 23, 38, 53, 68, 83, 98, 113, 128, 143, 158, 173, 188, 203, 218, 233 }; /* x */

/* 0x0223ABFC initGraphics */
void func_ov03_0223ABFC(void)
{
    func_ov03_0222FCB8("char/ybObjKb.ncl.l", sub_02003688);
    func_ov03_0222FCB8("char/jbBgStep3.ncg.l", sub_02002f54);
    func_ov03_0222FCB8("char/ybBgStep3.ncl.l", sub_02003758);
    func_ov03_0222FCB8("char/xb4Edit.nsc.l", sub_02003294);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 2;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x0223ABA0 procInit */
void func_ov03_0223ABA0(void)
{
    func_ov03_0224ADEC(2, 1, 1, 8);
    func_ov03_0224ADEC(2, 0, 0x15, 8);
    func_ov03_0224BA38(1, 1);
    func_ov03_0224BA38(0, 0x15);
    func_ov03_02233B00(func_ov03_0223AB14);
}

/* 0x0223AB14 procInit1: opens the keyboard */
void func_ov03_0223AB14(void)
{
    if (func_ov03_0224AECC(1) == 0 && func_ov03_0224AECC(0) == 0) {
        func_ov03_02231DA0();
        func_ov03_02244D90(0x14);
        if (data_02253AD8->length == 0) {
            func_ov03_02231D3C(FALSE);
        }
        if (data_02253AD8->length == MAX_LENGTH) {
            func_ov03_02231D28(FALSE);
        }
        func_ov03_02233B00(func_ov03_0223AAE8);
    }
}

/* 0x0223AAE8 procInit2: waits for the keyboard */
void func_ov03_0223AAE8(void)
{
    if (func_ov03_02231D50() != 0xff) {
        func_ov03_02233B00(func_ov03_0223AAD0);
    }
}

/* 0x0223AAD0 procScene */
void func_ov03_0223AAD0(void)
{
    func_ov03_0223A90C();
    func_ov03_0223A908();
}

/* 0x0223A90C input */
void func_ov03_0223A90C(void)
{
    s32 key = func_ov03_02231D50();

    switch (key) {
    case 0:
        break;
    case 0x80: /* erase */
        if (data_02253AD8->length != 0) {
            func_ov03_02244D90(3);
            data_02253AD8->length--;
            data_02253AD8->str[data_02253AD8->length] = '\0';
            if (data_02253AD8->length == 0) {
                func_ov03_02231D3C(FALSE);
            }
            func_ov03_02231D28(TRUE);
        }
        break;
    case 0x82: /* back */
        func_ov03_02244D90(7);
        data_02253AD8->result = EDIT_CANCELLED;
        func_ov03_02233B00(func_ov03_0223A8E4);
        return;
    case 0x83: /* OK */
        if (func_ov03_0223A28C()) {
            func_ov03_02244D90(6);
            data_02253AD8->result = EDIT_ENTERED;
        } else {
            data_02253AD8->result = EDIT_INVALID;
            func_ov03_02244D90(9);
        }
        Ov03SetObjEffect(data_02253AD8->cursor, 0x200, 0);
        func_ov03_02233B00(func_ov03_0223A8E4);
        return;
    case FONT_SPACE:
    default:
        if (data_02253AD8->length != MAX_LENGTH) {
            func_ov03_02244D90(1);
            data_02253AD8->str[data_02253AD8->length] = key;
            data_02253AD8->length++;
            func_ov03_02231D3C(TRUE);
            if (data_02253AD8->length == MAX_LENGTH) {
                func_ov03_02231D28(FALSE);
            }
        }
        break;
    }
    func_ov03_0223A5BC();
    func_ov03_0223A540();
}

/* 0x0223A908 draw */
void func_ov03_0223A908(void)
{
}

/* 0x0223A8E4 endScene */
void func_ov03_0223A8E4(void)
{
    func_ov03_0224AC50(8);
    func_ov03_02233B00(func_ov03_0223A8A8);
}

/* 0x0223A8A8 endScene1 */
void func_ov03_0223A8A8(void)
{
    if (func_ov03_0224AECC(1) == 0) {
        func_ov03_02231D64();
        func_ov03_02244D90(0x15);
        func_ov03_02233B00(func_ov03_0223A7D0);
    }
}

/* 0x0223A7D0 endScene2: when the keyboard is gone, asks whether to keep the text, or tells that it is no WEP key */
void func_ov03_0223A7D0(void)
{
    s32 msgIndices[2] = { 0x47, 0x48 };
    s32 fromList;

    if (!func_ov03_02231D0C()) {
        if (data_02253AD8->result == EDIT_CANCELLED) {
            func_ov03_02233B00(func_ov03_0223A6CC);
            return;
        }
        if (data_02253AD8->result == EDIT_INVALID) {
            func_ov03_02246A40(6, 3, 1, -1, 0);
            func_ov03_02233B00(func_ov03_0223A254);
            return;
        }
        func_ov03_02233A88(0, &fromList);
        func_ov03_02246A40(msgIndices[fromList], 2, 1, -1, 0);
        func_ov03_02233B00(func_ov03_0223A4D8);
    }
}

/* 0x0223A6CC endScene3 (public code): back to the settings or the list, or on to the test */
void func_ov03_0223A6CC(void)
{
    s32 field;
    s32 fromList;

    func_ov03_0222F998();
    func_ov03_0224C4B8(data_02253AD8->cursor);
    func_ov03_0224B1A0(0);
    func_ov03_0222FCB8("char/ybObjMain.ncl.l", sub_02003688);
    func_ov03_0224B9DC(1, 1);
    func_ov03_0224B9DC(0, 0x15);
    func_ov03_02233A88(&field, &fromList);
    if (fromList == 0) {
        func_ov03_02233AEC(2, 1);
        func_ov03_02233AB0(0, field);
        func_ov03_02233B00(func_ov03_0223E890);
    } else if (data_02253AD8->result == EDIT_CANCELLED) {
        func_ov03_02233AEC(0, 1);
        func_ov03_02233AB0(1, 0);
        func_ov03_02233B00(func_ov03_0223A11C);
    } else {
        func_ov03_02233AEC(0, 0);
        func_ov03_02233AB0(0, 1);
        func_ov03_02233B00(func_ov03_022424C0);
    }
    func_ov03_0224BAD4(&data_02253AD8);
}

/* 0x0223A5BC drawSsid: each character as a string of its own */
void func_ov03_0223A5BC(void)
{
    u16 rect[4] = { 0, 0, 0, 0 };
    u16 str[2];
    s32 column;
    s32 i;

    rect[1] = data_0224FD70[0];
    rect[2] = data_0224FD74[0];
    rect[3] = data_0224FD74[1];
    func_ov03_0224B01C(data_02253AD8->text, 0);
    str[1] = 0;
    for (i = 0, column = 0; i < MAX_LENGTH; i++, column++) {
        if (i == ROW_LENGTH) {
            rect[1] = data_0224FD70[1];
            column = 0;
        }
        if (data_02253AD8->str[i] == ' ') {
            str[0] = FONT_SPACE;
        } else {
            str[0] = data_02253AD8->str[i];
        }
        rect[0] = data_0224FD88[column];
        func_ov03_0224B034(data_02253AD8->text, rect[0], rect[1], rect[2], rect[3], 2, 0x480, str);
    }
    func_ov03_0224AF54(data_02253AD8->text);
}

/* 0x0223A540 dispCaret: the cursor behind the text */
void func_ov03_0223A540(void)
{
    u8 length = data_02253AD8->length;
    s32 column = length & 15;
    s32 row = length >> 4;

    if (length >= MAX_LENGTH) {
        column = 15;
        row = 1;
    }
    Ov03SetObjPosition(data_02253AD8->cursor, data_0224FD88[column], data_0224FD70[row]);
}

/* 0x0223A4D8 procWin: 0 = no, 1 = yes */
void func_ov03_0223A4D8(void)
{
    data_02253AD8->result = func_ov03_022469E0();
    switch (data_02253AD8->result) {
    case 0:
        func_ov03_02244D90(7);
        break;
    case 1:
        func_ov03_02244D90(0xe);
        break;
    default:
        return;
    }
    func_ov03_022469F4();
    func_ov03_02233B00(func_ov03_0223A428);
}

/* 0x0223A428 procWin1: takes the text, or goes back to the keyboard */
void func_ov03_0223A428(void)
{
    void (*take[2])(const u8 *text) = { func_ov03_02244C48, func_ov03_02244A9C };
    s32 field;

    if (!func_ov03_022469C4()) {
        if (data_02253AD8->result == 0) {
            Ov03SetObjEffect(data_02253AD8->cursor, 0, 0);
            func_ov03_02233B00(func_ov03_0223AB14);
            return;
        }
        func_ov03_02233A88(&field, 0);
        take[field](data_02253AD8->str);
        func_ov03_02233B00(func_ov03_0223A6CC);
    }
}

/* 0x0223A28C isCorrect (public code): an SSID that is not empty, or a WEP key of 5, 13 or 16 characters or 10, 26 or 32 hex digits */
BOOL func_ov03_0223A28C(void)
{
    s32 field;
    s32 fromList;
    s32 length;
    s32 i;

    func_ov03_02233A88(&field, &fromList);
    if (fromList == 1) {
        func_ov03_0222F9DC(0x35, -1, 0);
    }
    func_ov03_02233A88(&field, &fromList);
    if (field == 0) {
        if (data_02253AD8->str[0] != '\0') {
            return TRUE;
        }
        return FALSE;
    }
    if (fromList == 1 && data_02253AD8->str[0] == '\0') {
        return FALSE;
    }
    length = func_ov03_0224C8E8(data_02253AD8->str, MAX_LENGTH);
    switch (length) {
    case 0:
    case 5:
    case 13:
    case 16:
        return TRUE;
    case 10:
    case 26:
    case 32:
        for (i = 0; i < length; i++) {
            u8 c = data_02253AD8->str[i];

            if (!((c >= '0' && c <= '9') || (c >= 'A' && c <= 'F') || (c >= 'a' && c <= 'f'))) {
                return FALSE;
            }
        }
        return TRUE;
    default:
        return FALSE;
    }
}

/* 0x0223A254 procError */
void func_ov03_0223A254(void)
{
    if (func_ov03_022469E0() == 0) {
        func_ov03_02244D90(6);
        func_ov03_022469F4();
        func_ov03_02233B00(func_ov03_0223A204);
    }
}

/* 0x0223A204 procError1 */
void func_ov03_0223A204(void)
{
    if (!func_ov03_022469C4()) {
        Ov03SetObjEffect(data_02253AD8->cursor, 0, 0);
        func_ov03_02233B00(func_ov03_0223AB14);
    }
}
