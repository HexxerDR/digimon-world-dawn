/* ov03_02234b40: the main menu of the Wi-Fi setup screen (scenemenu.c of Nintendo's DWC utility): connection settings or options.
 * Our own C, but for one function:
 * Public code: pokebw2, lib/dwcutilui/src/scenemenu.c for 0x02234DBC, with our names.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib_f.h"
#include "ov03_util.h"

/* the places of the two buttons and of the cursor (the public version has the cursor's first; the ROM has the buttons' first) */
const Ov03Rect data_0224FC24[2] = { { 8, 32, 172, 160 }, { 180, 32, 248, 160 } };
const Ov03Rect data_0224FC34[2] = { { 6, 30, 158, 146 }, { 178, 30, 234, 146 } };
u8 data_02253A80; /* the chosen button */
void *data_02253A84; /* the palette that lights up a button */

void func_ov03_02234B40(void);
void func_ov03_02234B90(s32 direction);
void func_ov03_02234C14(void);
void func_ov03_02234CD8(void);
void func_ov03_02234D30(void);
void func_ov03_02234D58(void);
void func_ov03_02234DB8(void);
void func_ov03_02234DBC(void);
void func_ov03_02234F0C(void);
void func_ov03_02234F28(void);
void func_ov03_02234F5C(void);
void func_ov03_02234FA8(void);
void func_ov03_02235004(void);

/* 0x022350F8 DWCi_SceneMenu */
void func_ov03_022350F8(void)
{
    func_ov03_02235004();
    func_ov03_02230010(0);
    func_ov03_0222F9DC(0x2e, -1, 0);
    func_ov03_02244EC8(4);
    func_ov03_0222FDA0(data_0224FC34[data_02253A80].left, data_0224FC34[data_02253A80].right, data_0224FC34[data_02253A80].top,
                       data_0224FC34[data_02253A80].bottom);
    func_ov03_02233B00(func_ov03_02234FA8);
}

/* 0x02235004 initGraphics */
void func_ov03_02235004(void)
{
    char palettePath[] = "char/ybBgStep11.ncl.l";

    func_ov03_0222FCB8("char/jbBgStep1.ncg.l", sub_02002f54);
    func_ov03_0222FCB8("char/jbBgStep1.ncl.l", sub_02003758);
    func_ov03_0222FCB8("char/jb2Menu.nsc.l", sub_02003294);
    data_02253A84 = func_ov03_02249F1C(func_ov03_0222FD00(palettePath), 0, 4);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x02234FA8 procInit */
void func_ov03_02234FA8(void)
{
    func_ov03_0224ADEC(2, 1, 1, 8);
    func_ov03_0224ADEC(2, 0, 0x14, 8);
    func_ov03_0224BA38(1, 1);
    func_ov03_0224BA38(0, 0x14);
    func_ov03_02233B00(func_ov03_02234F5C);
}

/* 0x02234F5C procInit1 */
void func_ov03_02234F5C(void)
{
    if (func_ov03_0224AECC(1) == 0 && func_ov03_0224AECC(0) == 0) {
        func_ov03_0222FC30(0);
        func_ov03_02233B00(func_ov03_02234F28);
    }
}

/* 0x02234F28 procInit2: waits for the buttons at the bottom */
void func_ov03_02234F28(void)
{
    if (func_ov03_0222F858() != -2) {
        func_ov03_0222F7E0();
        func_ov03_02233B00(func_ov03_02234F0C);
    }
}

/* 0x02234F0C procScene */
void func_ov03_02234F0C(void)
{
    func_ov03_02234DBC();
    func_ov03_02234DB8();
    func_ov03_02234D58();
}

/* 0x02234DBC input (public code) */
void func_ov03_02234DBC(void)
{
    u32 i;

    for (i = 0; i < 2; i++) {
        if (func_ov03_0224BDF8(&data_0224FC24[i])) {
            func_ov03_0222F838(1);
            data_02253A80 = i;
            func_ov03_0222FDA0(data_0224FC34[data_02253A80].left, data_0224FC34[data_02253A80].right,
                               data_0224FC34[data_02253A80].top, data_0224FC34[data_02253A80].bottom);
            return;
        }
    }
    if (func_ov03_0224BF18(1)) {
        func_ov03_0222F838(1);
    } else if (func_ov03_0224BF18(2)) {
        func_ov03_0222F838(0);
    } else if (func_ov03_0224BEF4(0x40)) {
        func_ov03_02234B90(1);
    } else if (func_ov03_0224BEF4(0x80)) {
        func_ov03_02234B90(3);
    } else if (func_ov03_0224BEF4(0x20)) {
        func_ov03_02234B90(0);
    } else if (func_ov03_0224BEF4(0x10)) {
        func_ov03_02234B90(2);
    }
}

/* 0x02234DB8 draw */
void func_ov03_02234DB8(void)
{
}

/* 0x02234D58 button: 0 = back, 1 = the chosen button */
void func_ov03_02234D58(void)
{
    switch (func_ov03_0222F858()) {
    case 0:
        func_ov03_02244D90(7);
        func_ov03_02233B00(func_ov03_02234840);
        break;
    case 1:
        func_ov03_02244D90(6);
        func_ov03_02234B40();
        func_ov03_02233B00(func_ov03_02234D30);
        break;
    }
}

/* 0x02234D30 endScene */
void func_ov03_02234D30(void)
{
    func_ov03_0222F7C8();
    func_ov03_0224AC50(8);
    func_ov03_02233B00(func_ov03_02234CD8);
}

/* 0x02234CD8 endScene1 */
void func_ov03_02234CD8(void)
{
    if (func_ov03_0224AECC(1) == 0) {
        func_ov03_0224ADEC(3, 1, 1, 8);
        func_ov03_0224ADEC(3, 0, 0x14, 8);
        func_ov03_02233B00(func_ov03_02234C14);
    }
}

/* 0x02234C14 endScene2 */
void func_ov03_02234C14(void)
{
    if (func_ov03_0224AECC(1) == 0 && func_ov03_0224AECC(0) == 0) {
        func_ov03_0222FD60();
        func_ov03_0222F998();
        func_ov03_02249EE0(data_02253A84);
        func_ov03_0224B9DC(1, 1);
        func_ov03_0224B9DC(0, 0x14);
        switch (data_02253A80) {
        case 0:
            func_ov03_02233AEC(1, 0);
            func_ov03_02233B00(func_ov03_02241258);
            break;
        case 1:
            func_ov03_02233AEC(0, 0);
            func_ov03_02233B00(func_ov03_022364EC);
            break;
        }
    }
}

/* 0x02234B90 moveFocus: only left and right have an effect */
void func_ov03_02234B90(s32 direction)
{
    if (direction != 1 && direction != 3) {
        data_02253A80 ^= 1;
        func_ov03_02244D90(8);
        func_ov03_0222FDA0(data_0224FC34[data_02253A80].left, data_0224FC34[data_02253A80].right, data_0224FC34[data_02253A80].top,
                           data_0224FC34[data_02253A80].bottom);
    }
}

/* 0x02234B40 dispPushButton */
void func_ov03_02234B40(void)
{
    u8 rows[2] = { 1, 2 };

    func_ov03_02243320(data_02253A84, rows[data_02253A80], rows[data_02253A80]);
}
