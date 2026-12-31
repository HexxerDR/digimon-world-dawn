/* ov03_0224045c: the choice of the connection on the Wi-Fi setup screen (scenesetselectap.c of Nintendo's DWC utility): three
 * connections with a button to erase each, and the Nintendo Wi-Fi USB Connector. Our own C, but for one function:
 * Public code: pokebw2, lib/dwcutilui/src/scenesetselectap.c for 0x02240E04, with our names.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib_f.h"
#include "shared/arm9_lib_g.h"
#include "ov03_util.h"
#include "ov03_w5o15.h"

/* the buttons, as the cursor goes over them */
enum { BUTTON_CONNECTION0, BUTTON_CONNECTION1, BUTTON_CONNECTION2, BUTTON_USB, BUTTON_ERASE0, BUTTON_ERASE1, BUTTON_ERASE2, BUTTONS };
#define CONNECTIONS 3

enum { END_NOT_YET, END_CHOSEN, END_CANCELLED };

typedef struct {
    void *palette; /* lights up the button chosen */
    Ov03Cell *buttons[CONNECTIONS]; /* 0x04 */
    Ov03Cell *eraseButtons[CONNECTIONS]; /* 0x10: 0 = the connection is not in use */
    u8 column; /* 0x1c: where the USB button goes back to */
    u8 end; /* 0x1d */
} Ov03ApScene;

/* In the order in which they stand in the ROM, as in scenesetlist.c (0223C338). It gives the ROM's layout, but is not proven to be the
 * original one; the public version's order belongs to the DSi's layout and does not give this one. */
const u8 data_0224FF1C[4] = { 0x13, 0x14, 0x12, 0x56 }; /* a connection's button by the way it was set up, 3 = not in use */
const s8 data_0224FF28[6] = { 3, 45, 39, 29, 50, 48 }; /* where the connection's number stands in the question, by language */
const u16 data_0224FF48[CONNECTIONS * 2][2] = { { 8, 48 }, { 90, 48 }, { 172, 48 }, { 12, 88 }, { 94, 88 }, { 176, 88 } };
/* left, top, right, bottom: where each button is touched, and where the cursor frames it */
const Ov03Rect data_0224FF60[BUTTONS] = {
    { 8, 32, 84, 86 }, { 90, 32, 166, 86 }, { 172, 32, 248, 86 }, { 8, 120, 248, 160 },
    { 8, 84, 84, 112 }, { 90, 84, 166, 112 }, { 172, 84, 248, 112 },
};
const Ov03Rect data_0224FF98[BUTTONS] = {
    { 6, 30, 70, 72 }, { 88, 30, 152, 72 }, { 170, 30, 234, 72 }, { 6, 118, 234, 146 },
    { 9, 84, 67, 112 }, { 91, 84, 149, 112 }, { 173, 84, 231, 112 },
};

u8 data_02253B10; /* the cursor */
Ov03ApScene *data_02253B14;

void func_ov03_0224045C(void);
void func_ov03_02240540(void);
void func_ov03_02240570(void);
void func_ov03_022406E8(void);
void func_ov03_02240780(s32 direction);
void func_ov03_022409A0(void);
void func_ov03_02240A28(void);
void func_ov03_02240BE8(void);
void func_ov03_02240C80(void);
void func_ov03_02240CC4(void);
void func_ov03_02240E00(void);
void func_ov03_02240E04(void);
void func_ov03_02240F1C(void);
void func_ov03_02240F38(void);
void func_ov03_02240F7C(void);
void func_ov03_02240FC8(void);
void func_ov03_02241024(void);
void func_ov03_02241140(void);

/* 0x02241258 DWCi_SceneSetSelectAp */
void func_ov03_02241258(void)
{
    data_02253B14 = func_ov03_0224BB24(sizeof(Ov03ApScene), 4);
    data_02253B14->end = END_NOT_YET;
    func_ov03_02241140();
    func_ov03_02230010(1);
    func_ov03_0222F9DC(0x2f, -1, 0);
    func_ov03_0222FC68(0);
    func_ov03_02241024();
    func_ov03_022409A0();
    func_ov03_02233B00(func_ov03_02240FC8);
}

/* 0x02241140 initGraphics */
void func_ov03_02241140(void)
{
    char palettePath[] = "char/ybBgStep11.ncl.l";

    func_ov03_0222FCB8("char/ybObjWay.ncl.l", sub_02003688);
    func_ov03_0222FCB8("char/jbBgStep1.ncg.l", sub_02002f54);
    func_ov03_0222FCB8("char/jbBgStep1.ncl.l", sub_02003758);
    func_ov03_0222FCB8("char/jb2Ap.nsc.l", sub_02003294);
    data_02253B14->palette = func_ov03_02249F1C(func_ov03_0222FD00(palettePath), 0, 4);
    func_ov03_0224BA38(1, 0x10);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x02241024 initObj */
void func_ov03_02241024(void)
{
    s32 status;
    s32 i;

    for (i = 0; i < CONNECTIONS; i++) {
        status = func_ov03_02244850(i);
        if (status == OV03_SETUP_NONE) {
            status = 3;
        } else {
            s32 pos = i + CONNECTIONS;

            data_02253B14->eraseButtons[i] = func_ov03_0224A950(0, 0x11, 1);
            func_ov03_0224A3CC(data_02253B14->eraseButtons[i], -1, data_0224FF48[pos][0], data_0224FF48[pos][1]);
            func_ov03_0224A358(data_02253B14->eraseButtons[i], -1, 3);
        }
        data_02253B14->buttons[i] = func_ov03_0224A950(0, data_0224FF1C[status], 1);
        func_ov03_0224A3CC(data_02253B14->buttons[i], -1, data_0224FF48[i][0], data_0224FF48[i][1]);
        func_ov03_0224A358(data_02253B14->buttons[i], -1, 3);
    }
}

/* 0x02240FC8 procInit */
void func_ov03_02240FC8(void)
{
    func_ov03_0224ADEC(2, 1, 1, 8);
    func_ov03_0224ADEC(2, 0, 0x14, 8);
    func_ov03_0224BA38(1, 1);
    func_ov03_0224BA38(0, 0x14);
    func_ov03_02233B00(func_ov03_02240F7C);
}

/* 0x02240F7C procInit1 */
void func_ov03_02240F7C(void)
{
    if (func_ov03_0224AECC(1) != 0) {
        return;
    }
    if (func_ov03_0224AECC(0) != 0) {
        return;
    }
    func_ov03_0222FC30(0);
    func_ov03_02233B00(func_ov03_02240F38);
}

/* 0x02240F38 procInit2 */
void func_ov03_02240F38(void)
{
    if (func_ov03_0222F858() == -2) {
        return;
    }
    if (func_ov03_02245344() == 1) {
        return;
    }
    func_ov03_0222F7E0();
    func_ov03_02233B00(func_ov03_02240F1C);
}

/* 0x02240F1C procScene */
void func_ov03_02240F1C(void)
{
    func_ov03_02240E04();
    func_ov03_02240E00();
    func_ov03_02240CC4();
}

/* 0x02240E04 input (public code) */
void func_ov03_02240E04(void)
{
    u32 i;

    for (i = 0; i < BUTTONS; i++) {
        if (func_ov03_0224BDF8(&data_0224FF60[i])) {
            func_ov03_0222F838(1);
            data_02253B10 = i;
            func_ov03_022409A0();
            return;
        }
    }
    if (func_ov03_0224BF18(1)) {
        func_ov03_0222F838(1);
    } else if (func_ov03_0224BF18(2)) {
        func_ov03_0222F838(0);
    } else if (func_ov03_0224BEF4(0x40)) {
        func_ov03_02240780(1);
    } else if (func_ov03_0224BEF4(0x80)) {
        func_ov03_02240780(3);
    } else if (func_ov03_0224BEF4(0x20)) {
        func_ov03_02240780(0);
    } else if (func_ov03_0224BEF4(0x10)) {
        func_ov03_02240780(2);
    }
}

/* 0x02240E00 draw */
void func_ov03_02240E00(void)
{
}

/* 0x02240CC4 button: B goes back to the menu, or ends the utility if it was started for the settings */
void func_ov03_02240CC4(void)
{
    s32 index;

    switch (func_ov03_0222F858()) {
    case 0:
        switch (func_ov03_02233A60()) {
        case 0:
            func_ov03_02244D90(7);
            data_02253B14->end = END_CANCELLED;
            break;
        case 1:
            func_ov03_0222F7C8();
            func_ov03_02233B00(func_ov03_02234840);
            return;
        }
        break;
    case 1:
        data_02253B14->end = END_CHOSEN;
        if (data_02253B10 >= BUTTON_ERASE0) {
            index = data_02253B10 - BUTTON_ERASE0;
            if (func_ov03_02244850(index) == OV03_SETUP_NONE) {
                func_ov03_02244D90(9);
                func_ov03_0222F824(-1);
                return;
            }
            func_ov03_02244D90(6);
            func_ov03_02246A40(0x46, 0, 1, data_0224FF28[func_ov03_02233A78()], index + 1);
            func_ov03_022406E8();
            func_ov03_0222F7C8();
            func_ov03_02233B00(func_ov03_02240570);
            return;
        }
        if (data_02253B10 <= BUTTON_CONNECTION2) {
            func_ov03_02244768(data_02253B10);
        }
        func_ov03_02244D90(6);
        func_ov03_0224045C();
        break;
    default:
        return;
    }
    func_ov03_02233B00(func_ov03_02240C80);
}

/* 0x02240C80 endScene */
void func_ov03_02240C80(void)
{
    if (data_02253B14->end == END_CANCELLED) {
        func_ov03_0224544C();
    }
    func_ov03_0222F7C8();
    func_ov03_0224AC50(8);
    func_ov03_02233B00(func_ov03_02240BE8);
}

/* 0x02240BE8 endScene1 */
void func_ov03_02240BE8(void)
{
    if (func_ov03_0224AECC(1) != 0) {
        return;
    }
    if (data_02253B14->end == END_CHOSEN) {
        if (data_02253B10 == BUTTON_USB || OV03_CONNECTION(func_ov03_02244CA8())->setType != OV03_SETUP_NONE) {
            func_ov03_0222F86C();
        }
    }
    func_ov03_0224ADEC(3, 1, 1, 8);
    func_ov03_0224ADEC(3, 0, 0x14, 8);
    func_ov03_02233B00(func_ov03_02240A28);
}

/* 0x02240A28 endScene2 */
void func_ov03_02240A28(void)
{
    u32 i;

    if (func_ov03_0224AECC(1) != 0) {
        return;
    }
    if (func_ov03_0224AECC(0) != 0) {
        return;
    }
    if (!func_ov03_02244F18()) {
        return;
    }
    if (!func_ov03_0222F7F8()) {
        return;
    }
    for (i = 0; i < CONNECTIONS; i++) {
        if (data_02253B14->buttons[i] != 0) {
            func_ov03_0224A62C(data_02253B14->buttons[i]);
        }
    }
    for (i = 0; i < CONNECTIONS; i++) {
        if (data_02253B14->eraseButtons[i] != 0) {
            func_ov03_0224A62C(data_02253B14->eraseButtons[i]);
        }
    }
    func_ov03_0222FD60();
    func_ov03_0222F998();
    func_ov03_02249EE0(data_02253B14->palette);
    func_ov03_0222FCB8("char/ybObjMain.ncl.l", sub_02003688);
    func_ov03_0224B9DC(1, 1);
    func_ov03_0224B9DC(0, 0x14);
    if (data_02253B14->end == END_CANCELLED) {
        func_ov03_02233AEC(0, 0);
        func_ov03_02233B00(func_ov03_022350F8);
    } else {
        switch (data_02253B10) {
        case BUTTON_CONNECTION0:
        case BUTTON_CONNECTION1:
        case BUTTON_CONNECTION2:
            func_ov03_02233AEC(2, 0);
            if (OV03_CONNECTION(func_ov03_02244CA8())->setType == OV03_SETUP_NONE) {
                func_ov03_02233B00(func_ov03_02241A08);
            } else {
                func_ov03_02233AB0(0, 0);
                func_ov03_0223C338(0);
                func_ov03_02233B00(func_ov03_0223E890);
            }
            break;
        case BUTTON_USB:
            func_ov03_02233AEC(2, 1);
            func_ov03_02233B00(func_ov03_02242B60);
            break;
        }
    }
    func_ov03_0224BAD4(&data_02253B14);
}

/* 0x022409A0 dispFocus */
void func_ov03_022409A0(void)
{
    if (data_02253B10 < BUTTON_ERASE0) {
        func_ov03_0222FDA0(data_0224FF98[data_02253B10].left, data_0224FF98[data_02253B10].right, data_0224FF98[data_02253B10].top,
                           data_0224FF98[data_02253B10].bottom);
        return;
    }
    func_ov03_0222FE8C(0, data_0224FF98[data_02253B10].left, data_0224FF98[data_02253B10].right, data_0224FF98[data_02253B10].top);
}

/* 0x02240780 moveFocus: 0 = left, 1 = up, 2 = right, 3 = down */
void func_ov03_02240780(s32 direction)
{
    u8 column;
    s32 erase;
    BOOL moved = TRUE;

    switch (data_02253B10) {
    case BUTTON_CONNECTION0:
        data_02253B14->column = 0;
        if (direction == 0) {
            data_02253B10 = BUTTON_CONNECTION2;
        } else if (direction == 2) {
            data_02253B10 = BUTTON_CONNECTION1;
        } else if (direction == 1) {
            data_02253B10 = BUTTON_USB;
        } else {
            data_02253B10 = BUTTON_ERASE0;
        }
        break;
    case BUTTON_CONNECTION1:
        data_02253B14->column = 1;
        if (direction == 0) {
            data_02253B10 = BUTTON_CONNECTION0;
        } else if (direction == 2) {
            data_02253B10 = BUTTON_CONNECTION2;
        } else if (direction == 1) {
            data_02253B10 = BUTTON_USB;
        } else {
            data_02253B10 = BUTTON_ERASE1;
        }
        break;
    case BUTTON_CONNECTION2:
        data_02253B14->column = 2;
        if (direction == 0) {
            data_02253B10 = BUTTON_CONNECTION1;
        } else if (direction == 2) {
            data_02253B10 = BUTTON_CONNECTION0;
        } else if (direction == 1) {
            data_02253B10 = BUTTON_USB;
        } else {
            data_02253B10 = BUTTON_ERASE2;
        }
        break;
    case BUTTON_USB:
        column = data_02253B14->column;
        erase = column + BUTTON_ERASE0;
        if (direction == 1) {
            data_02253B10 = erase;
        } else if (direction == 3) {
            data_02253B10 = column;
        } else {
            moved = FALSE;
        }
        break;
    case BUTTON_ERASE0:
        data_02253B14->column = 0;
        if (direction == 0) {
            data_02253B10 = BUTTON_ERASE2;
        } else if (direction == 2) {
            data_02253B10 = BUTTON_ERASE1;
        } else if (direction == 1) {
            data_02253B10 = BUTTON_CONNECTION0;
        } else {
            data_02253B10 = BUTTON_USB;
        }
        break;
    case BUTTON_ERASE1:
        data_02253B14->column = 1;
        if (direction == 0) {
            data_02253B10 = BUTTON_ERASE0;
        } else if (direction == 2) {
            data_02253B10 = BUTTON_ERASE2;
        } else if (direction == 1) {
            data_02253B10 = BUTTON_CONNECTION1;
        } else {
            data_02253B10 = BUTTON_USB;
        }
        break;
    case BUTTON_ERASE2:
        data_02253B14->column = 2;
        if (direction == 0) {
            data_02253B10 = BUTTON_ERASE1;
        } else if (direction == 2) {
            data_02253B10 = BUTTON_ERASE0;
        } else if (direction == 1) {
            data_02253B10 = BUTTON_CONNECTION2;
        } else {
            data_02253B10 = BUTTON_USB;
        }
        break;
    }
    if (moved) {
        func_ov03_02244D90(8);
        func_ov03_022409A0();
    }
}

/* 0x022406E8 dispPushClear: shows the erase button pressed */
void func_ov03_022406E8(void)
{
    s32 index = data_02253B10 - BUTTON_ERASE0;

    func_ov03_0224A9D0(0, 0x32, func_ov03_0224A620(data_02253B14->eraseButtons[index], 0));
    func_ov03_0224A3CC(data_02253B14->eraseButtons[index], -1, data_0224FF48[index + 3][0], data_0224FF48[index + 3][1]);
    func_ov03_0224A358(data_02253B14->eraseButtons[index], -1, 3);
}

/* 0x02240570 procErase: the answer to the question */
void func_ov03_02240570(void)
{
    s32 index = data_02253B10 - BUTTON_ERASE0;

    switch (func_ov03_022469E0()) {
    case 1:
        func_ov03_02244D90(0xe);
        func_ov03_022443FC(index);
        func_ov03_0224A9D0(0, data_0224FF1C[3], func_ov03_0224A620(data_02253B14->buttons[index], 0));
        func_ov03_0224A3CC(data_02253B14->buttons[index], -1, data_0224FF48[index][0], data_0224FF48[index][1]);
        func_ov03_0224A358(data_02253B14->buttons[index], -1, 3);
        func_ov03_0224A62C(data_02253B14->eraseButtons[index]);
        data_02253B14->eraseButtons[index] = 0;
        break;
    case 0:
        func_ov03_02244D90(7);
        func_ov03_0224A9D0(0, 0x11, func_ov03_0224A620(data_02253B14->eraseButtons[index], 0));
        func_ov03_0224A3CC(data_02253B14->eraseButtons[index], -1, data_0224FF48[index + 3][0], data_0224FF48[index + 3][1]);
        func_ov03_0224A358(data_02253B14->eraseButtons[index], -1, 3);
        break;
    default:
        return;
    }
    func_ov03_022469F4();
    func_ov03_02233B00(func_ov03_02240540);
}

/* 0x02240540 procErase1 */
void func_ov03_02240540(void)
{
    if (!func_ov03_022469C4()) {
        func_ov03_0222F7E0();
        func_ov03_02233B00(func_ov03_02240F1C);
    }
}

/* 0x0224045C dispPush: lights up the button chosen */
void func_ov03_0224045C(void)
{
    u8 rows[4] = { 3, 4, 5, 7 };
    u8 palettes[4] = { 10, 9, 11, 6 };
    s32 status;

    if (data_02253B10 > BUTTON_USB) {
        return;
    }
    func_ov03_02243320(data_02253B14->palette, rows[data_02253B10], rows[data_02253B10]);
    if (data_02253B10 == BUTTON_USB) {
        return;
    }
    status = func_ov03_02244850(data_02253B10);
    if (status > 2) {
        status = 3;
    }
    func_ov03_0224A4D8(data_02253B14->buttons[data_02253B10], -1, 0, palettes[status]);
}
