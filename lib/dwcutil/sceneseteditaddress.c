/* ov03_0223ae08: the number pad screen of the Wi-Fi setup: IP address, subnet mask, gateway and the two DNS servers
 * (sceneseteditaddress.c of Nintendo's DWC utility). Our own C, but for three functions:
 * Public code: pokebw2, lib/dwcutilui/src/sceneseteditaddress.c for 0x0223B080, 0x0223B534 and 0x0223BA8C, with our names.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_f.h"
#include "shared/arm9_lib_g.h"
#include "ov03_util.h"
#include "ov03_w5o15.h"

#define DIGITS 12
#define LAST_GROUP 3

enum { EDIT_CANCELLED, EDIT_ENTERED, EDIT_INVALID };

typedef struct {
    Ov03Text *text;
    Ov03Oam *cursor; /* 0x04 */
    u8 digits[DIGITS]; /* 0x08: four numbers of three digits each, on the right with blanks or 0 before them */
    u8 group; /* 0x14: the number that the cursor is on */
    u8 result; /* 0x15: how the entry ended, then the answer to the question */
} Ov03AddressEdit;

const u8 data_0224FDB0[DIGITS] = { 49, 61, 73, 90, 102, 114, 131, 143, 155, 172, 184, 196 }; /* x of each digit */

Ov03AddressEdit *data_02253ADC;

void func_ov03_0223AE08(void);
void func_ov03_0223AE58(void);
BOOL func_ov03_0223AE90(void);
void func_ov03_0223AFF4(void);
void func_ov03_0223B080(void);
void func_ov03_0223B134(void);
void func_ov03_0223B19C(void);
void func_ov03_0223B1FC(void);
void func_ov03_0223B2E0(void);
void func_ov03_0223B388(void);
void func_ov03_0223B434(void);
void func_ov03_0223B470(void);
void func_ov03_0223B494(void);
BOOL func_ov03_0223B498(s32 min);
void func_ov03_0223B534(void);
void func_ov03_0223B878(void);
void func_ov03_0223B890(void);
void func_ov03_0223B8BC(void);
void func_ov03_0223B958(void);
void func_ov03_0223B9B4(void);

/* 0x0223BA8C DWCi_SceneSetEditAddress (public code) */
void func_ov03_0223BA8C(void)
{
    void (*read[5])(u8 *digits) = {
        func_ov03_02244990, func_ov03_0224494C, func_ov03_02244900, func_ov03_022448B4, func_ov03_02244868,
    };
    u8 msgIndices[5] = { 0x3f, 0x40, 0x41, 0x42, 0x43 };
    s32 field;
    Ov03AddressEdit *edit;

    data_02253ADC = func_ov03_0224BB24(sizeof(Ov03AddressEdit), 4);
    func_ov03_02233A88(&field, 0);
    read[field](data_02253ADC->digits);
    edit = data_02253ADC;
    if (sub_0201a1c0(edit->digits, "  0", 3) != 0) {
        edit->group = LAST_GROUP;
    } else {
        sub_02007528(edit->digits, 0, sizeof(edit->digits));
        data_02253ADC->group = 0;
    }
    func_ov03_0223B9B4();
    func_ov03_02230010(field + 0xb);
    func_ov03_0222F9DC(msgIndices[field], -1, 0);
    func_ov03_0222FC68(2);
    data_02253ADC->text = func_ov03_0224B334(0, 0);
    data_02253ADC->cursor = func_ov03_0224A998(0, 0x3f);
    Ov03SetObjPriority(data_02253ADC->cursor, 3);
    func_ov03_0223B19C();
    func_ov03_0223B1FC();
    func_ov03_02233B00(func_ov03_0223B958);
}

/* 0x0223B9B4 initGraphics */
void func_ov03_0223B9B4(void)
{
    func_ov03_0222FCB8("char/ybObjKb.ncl.l", sub_02003688);
    func_ov03_0222FCB8("char/jbBgStep3.ncg.l", sub_02002f54);
    func_ov03_0222FCB8("char/ybBgStep3.ncl.l", sub_02003758);
    func_ov03_0222FCB8("char/xb4EditAddr.nsc.l", sub_02003294);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 2;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x0223B958 procInit */
void func_ov03_0223B958(void)
{
    func_ov03_0224ADEC(2, 1, 1, 8);
    func_ov03_0224ADEC(2, 0, 0x15, 8);
    func_ov03_0224BA38(1, 1);
    func_ov03_0224BA38(0, 0x15);
    func_ov03_02233B00(func_ov03_0223B8BC);
}

/* 0x0223B8BC procInit1: opens the number pad */
void func_ov03_0223B8BC(void)
{
    if (func_ov03_0224AECC(1) == 0 && func_ov03_0224AECC(0) == 0) {
        func_ov03_022334A8();
        func_ov03_02244D90(0x14);
        if (data_02253ADC->group == 0) {
            func_ov03_02233444(FALSE);
            func_ov03_0223341C(FALSE);
        } else {
            if (func_ov03_0223B498(26)) {
                func_ov03_02233430(FALSE);
            }
            func_ov03_0223341C(FALSE);
        }
        func_ov03_02233B00(func_ov03_0223B890);
    }
}

/* 0x0223B890 procInit2: waits for the number pad */
void func_ov03_0223B890(void)
{
    if (func_ov03_02233458() != 0x1f) {
        func_ov03_02233B00(func_ov03_0223B878);
    }
}

/* 0x0223B878 procScene */
void func_ov03_0223B878(void)
{
    func_ov03_0223B534();
    func_ov03_0223B494();
}

/* 0x0223B534 input (public code) */
void func_ov03_0223B534(void)
{
    s32 key = func_ov03_02233458();
    u8 *digits;
    s32 first;

    switch (key) {
    case 0:
        return;
    case 0x10: /* erase */
        if (data_02253ADC->group == 0 && data_02253ADC->digits[2] == 0) {
            break;
        }
        func_ov03_02244D90(3);
        if (data_02253ADC->digits[data_02253ADC->group * 3 + 2] == 0) {
            data_02253ADC->group--;
        }
        sub_02007528(&data_02253ADC->digits[data_02253ADC->group * 3], 0, 3);
        if (data_02253ADC->group == 0 && data_02253ADC->digits[2] == 0) {
            func_ov03_02233444(FALSE);
        }
        func_ov03_02233430(TRUE);
        func_ov03_0223341C(FALSE);
        break;
    case 0x11: /* the next number */
        if (data_02253ADC->group < LAST_GROUP && data_02253ADC->digits[data_02253ADC->group * 3 + 2] != 0) {
            func_ov03_02244D90(1);
            data_02253ADC->group++;
            func_ov03_0223341C(FALSE);
        }
        break;
    case 0x12: /* back */
        data_02253ADC->result = EDIT_CANCELLED;
        func_ov03_02244D90(7);
        func_ov03_02233B00(func_ov03_0223B470);
        return;
    case 0x13: /* OK */
        if (func_ov03_0223AE90()) {
            func_ov03_02244D90(6);
            data_02253ADC->result = EDIT_ENTERED;
        } else {
            data_02253ADC->result = EDIT_INVALID;
            func_ov03_02244D90(9);
        }
        data_02253ADC->group = LAST_GROUP;
        Ov03SetObjEffect(data_02253ADC->cursor, 0x200, 0);
        func_ov03_0223B19C();
        func_ov03_0223AFF4();
        func_ov03_02233B00(func_ov03_0223B470);
        return;
    default:
        if (data_02253ADC->group == LAST_GROUP && func_ov03_0223B498(26)) {
            break;
        }
        func_ov03_02244D90(1);
        digits = data_02253ADC->digits;
        first = data_02253ADC->group * 3;
        if (digits[first + 2] == 0) {
            digits[first + 2] = key;
        } else if (digits[first + 1] == 0) {
            digits[first + 1] = digits[first + 2];
            digits[first + 2] = key;
            if (func_ov03_0223B498(26)) {
                if (data_02253ADC->group < LAST_GROUP) {
                    data_02253ADC->group++;
                }
            }
        } else {
            digits[first] = digits[first + 1];
            digits[first + 1] = digits[first + 2];
            digits[first + 2] = key;
            if (data_02253ADC->group < LAST_GROUP) {
                data_02253ADC->group++;
            }
        }
        func_ov03_02233444(TRUE);
        if (data_02253ADC->group < LAST_GROUP) {
            func_ov03_0223341C(TRUE);
        } else {
            func_ov03_0223341C(FALSE);
        }
        if (data_02253ADC->group == LAST_GROUP && func_ov03_0223B498(26)) {
            func_ov03_02233430(FALSE);
        }
        break;
    }
    func_ov03_0223B1FC();
    func_ov03_0223B19C();
}

/* 0x0223B498: the number at the cursor has three digits, or is at least min */
BOOL func_ov03_0223B498(s32 min)
{
    u8 number[4];
    u8 *group = &data_02253ADC->digits[data_02253ADC->group * 3];
    s32 i;

    if (group[0] != 0 && group[0] != ' ') {
        return TRUE;
    }
    sub_020075bc(group, number, 3);
    number[3] = '\0';
    for (i = 0; i < 3; i++) {
        if (number[i] != 0) {
            break;
        }
        number[i] = ' ';
    }
    if (sub_0201fb80(number) >= min) {
        return TRUE;
    }
    return FALSE;
}

/* 0x0223B494 draw */
void func_ov03_0223B494(void)
{
}

/* 0x0223B470 endScene */
void func_ov03_0223B470(void)
{
    func_ov03_0224AC50(8);
    func_ov03_02233B00(func_ov03_0223B434);
}

/* 0x0223B434 endScene1 */
void func_ov03_0223B434(void)
{
    if (func_ov03_0224AECC(1) == 0) {
        func_ov03_0223346C();
        func_ov03_02244D90(0x15);
        func_ov03_02233B00(func_ov03_0223B388);
    }
}

/* 0x0223B388 endScene2: when the number pad is gone, asks whether to keep the address, or tells that it is not valid */
void func_ov03_0223B388(void)
{
    if (!func_ov03_02233400()) {
        if (data_02253ADC->result == EDIT_CANCELLED) {
            func_ov03_02233B00(func_ov03_0223B2E0);
            return;
        }
        if (data_02253ADC->result == EDIT_INVALID) {
            func_ov03_02246A40(6, 3, 1, -1, 0);
            func_ov03_02233B00(func_ov03_0223AE58);
            return;
        }
        func_ov03_02246A40(0x47, 2, 1, -1, 0);
        func_ov03_02233B00(func_ov03_0223B134);
    }
}

/* 0x0223B2E0 endScene3: back to the settings, to the row of the address (row 6 is a heading) */
void func_ov03_0223B2E0(void)
{
    s32 field;

    func_ov03_0222F998();
    func_ov03_0224C4B8(data_02253ADC->cursor);
    func_ov03_0224B1A0(0);
    func_ov03_0222FCB8("char/ybObjMain.ncl.l", sub_02003688);
    func_ov03_0224B9DC(1, 1);
    func_ov03_0224B9DC(0, 0x15);
    func_ov03_02233A88(&field, 0);
    if (field >= 3) {
        field++;
    }
    func_ov03_02233AEC(2, 1);
    func_ov03_02233AB0(0, field + 3);
    func_ov03_02233B00(func_ov03_0223E890);
    func_ov03_0224BAD4(&data_02253ADC);
}

const u16 data_0224FD9C[2] = { 11, 16 }; /* the size of a digit (a static of the next function in the public version) */

/* 0x0223B1FC drawAddress: each digit as a string of its own */
void func_ov03_0223B1FC(void)
{
    u16 rect[4] = { 0, 41, 0, 0 };
    u16 str[2];
    s32 i;

    rect[2] = data_0224FD9C[0];
    rect[3] = data_0224FD9C[1];
    func_ov03_0224B01C(data_02253ADC->text, 0);
    str[1] = 0;
    for (i = 0; i < DIGITS; i++) {
        str[0] = data_02253ADC->digits[i];
        rect[0] = data_0224FDB0[i];
        func_ov03_0224B034(data_02253ADC->text, rect[0], rect[1], rect[2], rect[3], 2, 0x480, str);
    }
    func_ov03_0224AF54(data_02253ADC->text);
}

/* 0x0223B19C dispCaret: the cursor under the last digit of its number */
void func_ov03_0223B19C(void)
{
    s32 group = data_02253ADC->group;

    if (group > LAST_GROUP) {
        group = LAST_GROUP;
    }
    Ov03SetObjPosition(data_02253ADC->cursor, data_0224FDB0[group * 3 + 2], 40);
}

/* 0x0223B134 procWin: 0 = no, 1 = yes */
void func_ov03_0223B134(void)
{
    data_02253ADC->result = func_ov03_022469E0();
    switch (data_02253ADC->result) {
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
    func_ov03_02233B00(func_ov03_0223B080);
}

/* 0x0223B080 procWin1 (public code): takes the address, or goes back to the number pad */
void func_ov03_0223B080(void)
{
    void (*take[5])(const u8 *digits) = {
        func_ov03_02244A80, func_ov03_02244A64, func_ov03_02244A40, func_ov03_02244A1C, func_ov03_022449F8,
    };
    s32 field;

    if (!func_ov03_022469C4()) {
        if (data_02253ADC->result == 0) {
            Ov03SetObjEffect(data_02253ADC->cursor, 0, 0);
            func_ov03_02233B00(func_ov03_0223B8BC);
            return;
        }
        func_ov03_02233A88(&field, 0);
        take[field](data_02253ADC->digits);
        func_ov03_02233B00(func_ov03_0223B2E0);
    }
}

/* 0x0223AFF4 arrangeAddress: blanks before each number, and a 0 where none was entered */
void func_ov03_0223AFF4(void)
{
    u8 *group;
    s32 i;
    s32 j;

    for (i = 0; i < 4; i++) {
        group = &data_02253ADC->digits[i * 3];
        for (j = 0; j < 3; j++) {
            if (group[j] != '0' && group[j] != ' ' && group[j] != 0) {
                break;
            }
            group[j] = j == 2 ? '0' : ' ';
        }
    }
    func_ov03_0223B1FC();
}

/* 0x0223AE90 isCorrect: every number is at most 255, and the address is a mask without gaps, or one that can be used */
BOOL func_ov03_0223AE90(void)
{
    u8 *group;
    s32 i;
    u8 max[4] = "255";
    s32 field;
    u8 address[4];
    s32 j;
    BOOL result;

    for (i = 0; i < 4; i++) {
        group = &data_02253ADC->digits[i * 3];
        if (group[0] != ' ') {
            for (j = 0; j < 3; j++) {
                if (group[j] > max[j]) {
                    return FALSE;
                }
                if (group[j] < max[j]) {
                    break;
                }
            }
        }
    }
    func_ov03_0224414C(data_02253ADC->digits, address);
    func_ov03_02233A88(&field, 0);
    if (field == 1) {
        result = FALSE;
        for (i = 0; i < 4; i++) {
            for (j = 0; j < 8; j++) {
                if (result) {
                    if (address[i] & (1 << (7 - j))) {
                        return FALSE;
                    }
                } else if (!(address[i] & (1 << (7 - j)))) {
                    result = TRUE;
                }
            }
        }
        return TRUE;
    }
    return sub_020a9588(address) != 0;
}

/* 0x0223AE58 procError */
void func_ov03_0223AE58(void)
{
    if (func_ov03_022469E0() == 0) {
        func_ov03_02244D90(6);
        func_ov03_022469F4();
        func_ov03_02233B00(func_ov03_0223AE08);
    }
}

/* 0x0223AE08 procError1 */
void func_ov03_0223AE08(void)
{
    if (!func_ov03_022469C4()) {
        Ov03SetObjEffect(data_02253ADC->cursor, 0, 0);
        func_ov03_02233B00(func_ov03_0223B8BC);
    }
}
