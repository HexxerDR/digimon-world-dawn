/* ov03_022412c0: the choice of the way to set up a connection on the Wi-Fi setup screen (scenesetselectway.c of Nintendo's DWC utility):
 * search, AOSS, Rakuraku (in Japanese only) or by hand. Our own C; the order of the tables is from pokebw2,
 * lib/dwcutilui/src/scenesetselectway.c.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib_f.h"
#include "ov03_util.h"
#include "ov03_w5o15.h"

enum { WAY_SEARCH, WAY_AOSS, WAY_RAKU, WAY_BY_HAND, WAYS };

/* what a move does: nothing, or back to the button of the lower row that the cursor came from */
#define MOVE_STAY -1
#define MOVE_BACK -2

const s8 data_0224FFD4[6] = { 3, -1, -1, -1, -1, -1 }; /* where the connection's number stands in the message, by language */
/* without and with Rakuraku: where the cursor goes from each button to the left, up, right and down, where each is framed and touched */
const s8 data_0224FFF4[2][WAYS][4] = {
    { { -1, -2, -1, -2 }, { 3, 0, 3, 0 }, { -1, -1, -1, -1 }, { 1, 0, 1, 0 } },
    { { -1, -2, -1, -2 }, { 3, 0, 2, 0 }, { 1, 0, 3, 0 }, { 2, 0, 1, 0 } },
};
/* the public version has these two the other way round; the ROM shows this order */
const Ov03Rect data_02250054[2][WAYS] = {
    { { 6, 30, 234, 78 }, { 6, 98, 112, 146 }, { 0, 0, 0, 0 }, { 128, 98, 234, 146 } },
    { { 6, 30, 234, 78 }, { 6, 98, 86, 146 }, { 102, 98, 182, 146 }, { 198, 98, 234, 146 } },
};
const Ov03Rect data_02250014[2][WAYS] = {
    { { 8, 32, 248, 92 }, { 8, 100, 126, 160 }, { 0, 0, 0, 0 }, { 131, 100, 248, 160 } },
    { { 8, 32, 248, 92 }, { 8, 100, 100, 160 }, { 104, 100, 196, 160 }, { 200, 100, 248, 160 } },
};

s8 data_02253B18; /* the button of the lower row that the cursor came from */
s8 data_02253B1C; /* the cursor */
u8 data_02253B20; /* a button was chosen */
void *data_02253B24; /* a palette that lights up the button chosen */

void func_ov03_022412C0(void);
void func_ov03_02241320(s32 direction);
void func_ov03_02241418(void);
void func_ov03_02241578(void);
void func_ov03_022415E8(void);
void func_ov03_02241610(void);
void func_ov03_02241670(void);
void func_ov03_02241674(void);
void func_ov03_0224181C(void);
void func_ov03_02241838(void);
void func_ov03_0224186C(void);
void func_ov03_022418B8(void);
void func_ov03_02241914(void);

/* 0x02241A08 DWCi_SceneSetSelectWay */
void func_ov03_02241A08(void)
{
    Ov03SettingsEdit *edit = func_ov03_02244CA8();

    data_02253B20 = FALSE;
    if (data_02253B18 == WAY_SEARCH) {
        data_02253B18 = WAY_AOSS;
    }
    if (func_ov03_02233A78() != 0) {
        if (data_02253B1C == WAY_RAKU) {
            data_02253B1C = WAY_SEARCH;
        }
        if (data_02253B18 == WAY_RAKU) {
            data_02253B18 = WAY_AOSS;
        }
    }
    func_ov03_02241914();
    func_ov03_0222FFF0();
    func_ov03_0222F9DC(0x32, data_0224FFD4[func_ov03_02233A78()], edit->index + 1);
    func_ov03_0222FC68(1);
    func_ov03_0222FDA0(data_02250054[func_ov03_02233A40(1)][data_02253B1C].left,
                       data_02250054[func_ov03_02233A40(1)][data_02253B1C].right,
                       data_02250054[func_ov03_02233A40(1)][data_02253B1C].top,
                       data_02250054[func_ov03_02233A40(1)][data_02253B1C].bottom);
    func_ov03_02233B00(func_ov03_022418B8);
}

/* 0x02241914 initGraphics */
void func_ov03_02241914(void)
{
    char palettePath[] = "char/ybBgStep21.ncl.l";

    func_ov03_0222FCB8("char/jbBgStep2.ncg.l", sub_02002f54);
    func_ov03_0222FCB8("char/ybBgStep2.ncl.l", sub_02003758);
    func_ov03_0222FCB8("char/jb3Way.nsc.l", sub_02003294);
    data_02253B24 = func_ov03_02249F1C(func_ov03_0222FD00(palettePath), 0, 4);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x022418B8 procInit */
void func_ov03_022418B8(void)
{
    func_ov03_0224ADEC(2, 1, 1, 8);
    func_ov03_0224ADEC(2, 0, 0x14, 8);
    func_ov03_0224BA38(1, 1);
    func_ov03_0224BA38(0, 0x14);
    func_ov03_02233B00(func_ov03_0224186C);
}

/* 0x0224186C procInit1 */
void func_ov03_0224186C(void)
{
    if (func_ov03_0224AECC(1) != 0) {
        return;
    }
    if (func_ov03_0224AECC(0) != 0) {
        return;
    }
    func_ov03_0222FC30(0);
    func_ov03_02233B00(func_ov03_02241838);
}

/* 0x02241838 procInit2 */
void func_ov03_02241838(void)
{
    if (func_ov03_0222F858() == -2) {
        return;
    }
    func_ov03_0222F7E0();
    func_ov03_02233B00(func_ov03_0224181C);
}

/* 0x0224181C procScene */
void func_ov03_0224181C(void)
{
    func_ov03_02241674();
    func_ov03_02241670();
    func_ov03_02241610();
}

/* 0x02241674 input */
void func_ov03_02241674(void)
{
    u32 i;

    for (i = 0; i < WAYS; i++) {
        if (func_ov03_0224BDF8(&data_02250014[func_ov03_02233A40(1)][i])) {
            func_ov03_0222F838(1);
            data_02253B1C = i;
            func_ov03_0222FDA0(data_02250054[func_ov03_02233A40(1)][data_02253B1C].left,
                               data_02250054[func_ov03_02233A40(1)][data_02253B1C].right,
                               data_02250054[func_ov03_02233A40(1)][data_02253B1C].top,
                               data_02250054[func_ov03_02233A40(1)][data_02253B1C].bottom);
            return;
        }
    }
    if (func_ov03_0224BF18(1)) {
        func_ov03_0222F838(1);
        return;
    }
    if (func_ov03_0224BF18(2)) {
        func_ov03_0222F838(0);
        return;
    }
    if (func_ov03_0224BEF4(0x40)) {
        func_ov03_02241320(1);
        return;
    }
    if (func_ov03_0224BEF4(0x80)) {
        func_ov03_02241320(3);
        return;
    }
    if (func_ov03_0224BEF4(0x20)) {
        func_ov03_02241320(0);
        return;
    }
    if (func_ov03_0224BEF4(0x10)) {
        func_ov03_02241320(2);
    }
}

/* 0x02241670 draw */
void func_ov03_02241670(void)
{
}

/* 0x02241610 button */
void func_ov03_02241610(void)
{
    switch (func_ov03_0222F858()) {
    case 0:
        func_ov03_02244D90(7);
        break;
    case 1:
        func_ov03_02244D90(6);
        func_ov03_022412C0();
        data_02253B20 = TRUE;
        break;
    default:
        return;
    }
    func_ov03_02233B00(func_ov03_022415E8);
}

/* 0x022415E8 endScene */
void func_ov03_022415E8(void)
{
    func_ov03_0222F7C8();
    func_ov03_0224AC50(8);
    func_ov03_02233B00(func_ov03_02241578);
}

/* 0x02241578 endScene1 */
void func_ov03_02241578(void)
{
    if (func_ov03_0224AECC(1) != 0) {
        return;
    }
    if (data_02253B20) {
        func_ov03_0222F86C();
    }
    func_ov03_0224ADEC(3, 1, 1, 8);
    func_ov03_0224ADEC(3, 0, 0x14, 8);
    func_ov03_02233B00(func_ov03_02241418);
}

/* 0x02241418 endScene2 */
void func_ov03_02241418(void)
{
    if (func_ov03_0224AECC(1) != 0) {
        return;
    }
    if (func_ov03_0224AECC(0) != 0) {
        return;
    }
    if (!func_ov03_0222F7F8()) {
        return;
    }
    func_ov03_0222FD60();
    func_ov03_0222F998();
    func_ov03_02249EE0(data_02253B24);
    func_ov03_0224B9DC(1, 1);
    func_ov03_0224B9DC(0, 0x14);
    if (!data_02253B20) {
        func_ov03_02233AEC(2, 0);
        func_ov03_02233B00(func_ov03_02241258);
        return;
    }
    switch (data_02253B1C) {
    case WAY_SEARCH:
        func_ov03_02233AEC(2, 1);
        func_ov03_02233B00(func_ov03_022403E4);
        break;
    case WAY_AOSS:
        func_ov03_02233AEC(2, 1);
        func_ov03_02233B00(func_ov03_0223877C);
        break;
    case WAY_RAKU:
        func_ov03_02233AEC(2, 1);
        func_ov03_02233B00(func_ov03_0223FE3C);
        break;
    case WAY_BY_HAND:
        func_ov03_02233AEC(2, 0);
        func_ov03_02233AB0(0, 0);
        func_ov03_0223C338(1);
        func_ov03_02233B00(func_ov03_0223E890);
        break;
    }
}

/* 0x02241320 moveFocus: 0 = left, 1 = up, 2 = right, 3 = down */
void func_ov03_02241320(s32 direction)
{
    s32 cursor = data_02253B1C;
    s32 next = data_0224FFF4[func_ov03_02233A40(1)][cursor][direction];

    if (next == MOVE_STAY) {
        return;
    }
    if (next == WAY_SEARCH) {
        data_02253B18 = cursor;
    }
    if (next == MOVE_BACK) {
        data_02253B1C = data_02253B18;
    } else {
        data_02253B1C = next;
    }
    func_ov03_02244D90(8);
    func_ov03_0222FDA0(data_02250054[func_ov03_02233A40(1)][data_02253B1C].left,
                       data_02250054[func_ov03_02233A40(1)][data_02253B1C].right,
                       data_02250054[func_ov03_02233A40(1)][data_02253B1C].top,
                       data_02250054[func_ov03_02233A40(1)][data_02253B1C].bottom);
}

/* 0x022412C0 dispPush: lights up the button chosen */
void func_ov03_022412C0(void)
{
    u8 rows[WAYS] = { 1, 2, 3, 4 };

    func_ov03_02243320(data_02253B24, rows[data_02253B1C], rows[data_02253B1C]);
}
