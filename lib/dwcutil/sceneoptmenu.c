/* ov03_02235dec: the options menu of the Wi-Fi setup screen (sceneoptmenu.c of Nintendo's DWC utility): the console's information,
 * erase the settings, move them. Our own C, but for one function:
 * Public code: pokebw2, lib/dwcutilui/src/sceneoptmenu.c for 0x02236148, with our names.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_f.h"
#include "ov03_util.h"
#include "ov03_w5o15.h"

const u8 data_0224FC6C[3] = { 1, 2, 3 }; /* the rows of the palette that light up each button */
/* where the buttons are touched, and where the cursor goes */
const Ov03Rect data_0224FCA4[3] = { { 8, 36, 248, 68 }, { 8, 80, 248, 112 }, { 8, 124, 248, 156 } };
const Ov03Rect data_0224FCBC[3] = { { 6, 34, 234, 54 }, { 6, 78, 234, 98 }, { 6, 122, 234, 142 } };
const Ov03Point data_0224FC70 = { 224, 132 }; /* the sprite's position */

u8 data_02253A90; /* it was pressed */
u8 data_02253A8C; /* the chosen button */
void *data_02253A94; /* the palette that lights up a button */
Ov03Oam *data_02253A98; /* the sprite */

void func_ov03_02235DEC(void);
void func_ov03_02235E20(s32 direction);
void func_ov03_02235EC0(void);
void func_ov03_02236000(void);
void func_ov03_02236070(void);
void func_ov03_02236098(void);
void func_ov03_02236144(void);
void func_ov03_02236148(void);
void func_ov03_02236258(void);
void func_ov03_02236274(void);
void func_ov03_022362A8(void);
void func_ov03_022362F4(void);
void func_ov03_02236350(void);

/* 0x022364EC DWCi_SceneOptMenu */
void func_ov03_022364EC(void)
{
    data_02253A90 = FALSE;
    func_ov03_02236350();
    func_ov03_02230010(0x10);
    func_ov03_02244EC8(3);
    func_ov03_0222F9DC(0x39, -1, 0);
    data_02253A98 = func_ov03_0224A998(0, 0x5b);
    Ov03SetObjPosition(data_02253A98, data_0224FC70.x, data_0224FC70.y);
    Ov03SetObjPriority(data_02253A98, 3);
    func_ov03_0222FDA0(data_0224FCBC[data_02253A8C].left, data_0224FCBC[data_02253A8C].right, data_0224FCBC[data_02253A8C].top,
                       data_0224FCBC[data_02253A8C].bottom);
    func_ov03_02233B00(func_ov03_022362F4);
}

/* 0x02236350 initGraphics: without a Wi-Fi ID the buttons for erasing and moving are grey */
void func_ov03_02236350(void)
{
    char palettePath[] = "char/ybBgOption.ncl.l";
    char buttonPath[] = "char/ybBgOption1.ncl.l";
    Ov03WiFiInfo info;
    u8 *src;
    u8 *dst;
    s32 i;
    u8 *palette;

    func_ov03_0222FCB8("char/jbBgOption.ncg.l", sub_02002f54);
    func_ov03_0222FCB8("char/jb5OptMenu.nsc.l", sub_02003294);
    data_02253A94 = func_ov03_02249F1C(func_ov03_0222FD00(buttonPath), 0, 4);
    palette = func_ov03_02249F1C(func_ov03_0222FD00(palettePath), 0, 4);
    sub_020a9970(&info);
    if (info.userId == 0) {
        src = palette + 0xc0;
        dst = palette + 0x40;
        for (i = 0; i < 2; i++) {
            sub_020075bc(src, dst, 0x20);
            src += 0x20;
            dst += 0x20;
        }
    }
    sub_02005ce4(palette, 0x200);
    sub_02003758(palette, 0, 0x200);
    func_ov03_02249EE0(palette);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x022362F4 procInit */
void func_ov03_022362F4(void)
{
    func_ov03_0224ADEC(2, 1, 1, 8);
    func_ov03_0224ADEC(2, 0, 0x14, 8);
    func_ov03_0224BA38(1, 1);
    func_ov03_0224BA38(0, 0x14);
    func_ov03_02233B00(func_ov03_022362A8);
}

/* 0x022362A8 procInit1 */
void func_ov03_022362A8(void)
{
    if (func_ov03_0224AECC(1) == 0 && func_ov03_0224AECC(0) == 0) {
        func_ov03_0222FC30(0);
        func_ov03_02233B00(func_ov03_02236274);
    }
}

/* 0x02236274 procInit2: waits for the buttons at the bottom */
void func_ov03_02236274(void)
{
    if (func_ov03_0222F858() != -2) {
        func_ov03_0222F7E0();
        func_ov03_02233B00(func_ov03_02236258);
    }
}

/* 0x02236258 procScene */
void func_ov03_02236258(void)
{
    func_ov03_02236148();
    func_ov03_02236144();
    func_ov03_02236098();
}

/* 0x02236148 input (public code) */
void func_ov03_02236148(void)
{
    u32 i;

    for (i = 0; i < 3; i++) {
        if (func_ov03_0224BDF8(&data_0224FCA4[i])) {
            func_ov03_0222F838(1);
            data_02253A8C = i;
            func_ov03_0222FDA0(data_0224FCBC[data_02253A8C].left, data_0224FCBC[data_02253A8C].right,
                               data_0224FCBC[data_02253A8C].top, data_0224FCBC[data_02253A8C].bottom);
            return;
        }
    }
    if (func_ov03_0224BF18(1)) {
        func_ov03_0222F838(1);
    } else if (func_ov03_0224BF18(2)) {
        func_ov03_0222F838(0);
    } else if (func_ov03_0224BEF4(0x40)) {
        func_ov03_02235E20(1);
    } else if (func_ov03_0224BEF4(0x80)) {
        func_ov03_02235E20(3);
    }
}

/* 0x02236144 draw */
void func_ov03_02236144(void)
{
}

/* 0x02236098 button: 0 = back, 1 = the chosen button; without a Wi-Fi ID only the first one works */
void func_ov03_02236098(void)
{
    Ov03WiFiInfo info;

    switch (func_ov03_0222F858()) {
    case 0:
        func_ov03_02244D90(7);
        break;
    case 1:
        sub_020a9970(&info);
        if (data_02253A8C != 0 && info.userId == 0) {
            func_ov03_02244D90(9);
            func_ov03_0222F824(-1);
            return;
        }
        func_ov03_02244D90(6);
        func_ov03_02235DEC();
        data_02253A90 = TRUE;
        break;
    default:
        return;
    }
    func_ov03_02233B00(func_ov03_02236070);
}

/* 0x02236070 endScene */
void func_ov03_02236070(void)
{
    func_ov03_0222F7C8();
    func_ov03_0224AC50(8);
    func_ov03_02233B00(func_ov03_02236000);
}

/* 0x02236000 endScene1 */
void func_ov03_02236000(void)
{
    if (func_ov03_0224AECC(1) == 0) {
        if (data_02253A90) {
            func_ov03_0222F86C();
        }
        func_ov03_0224ADEC(3, 1, 1, 8);
        func_ov03_0224ADEC(3, 0, 0x14, 8);
        func_ov03_02233B00(func_ov03_02235EC0);
    }
}

/* 0x02235EC0 endScene2 */
void func_ov03_02235EC0(void)
{
    if (func_ov03_0224AECC(1) == 0 && func_ov03_0224AECC(0) == 0 && func_ov03_0222F7F8()) {
        func_ov03_0224C4B8(data_02253A98);
        func_ov03_0222FD60();
        func_ov03_0222F998();
        func_ov03_02249EE0(data_02253A94);
        func_ov03_0224B9DC(1, 1);
        func_ov03_0224B9DC(0, 0x14);
        if (!data_02253A90) {
            func_ov03_02233AEC(0, 0);
            func_ov03_02233B00(func_ov03_022350F8);
        } else {
            switch (data_02253A8C) {
            case 0:
                func_ov03_02233AEC(0, 1);
                func_ov03_02233B00(func_ov03_02235DB0);
                break;
            case 1:
                func_ov03_02233AEC(0, 1);
                func_ov03_02233B00(func_ov03_022355C8);
                break;
            case 2:
                func_ov03_02233AEC(0, 1);
                func_ov03_02233B00(func_ov03_02237194);
                break;
            }
        }
    }
}

/* 0x02235E20 moveFocus: up (1) and down through the three buttons, round and round */
void func_ov03_02235E20(s32 direction)
{
    if (direction == 1) {
        data_02253A8C = sub_02000d40(data_02253A8C + 2, 3);
    } else {
        data_02253A8C = sub_02000d40(data_02253A8C + 1, 3);
    }
    func_ov03_02244D90(8);
    func_ov03_0222FDA0(data_0224FCBC[data_02253A8C].left, data_0224FCBC[data_02253A8C].right, data_0224FCBC[data_02253A8C].top,
                       data_0224FCBC[data_02253A8C].bottom);
}

/* 0x02235DEC dispPush: lights up the chosen button */
void func_ov03_02235DEC(void)
{
    func_ov03_02243320(data_02253A94, data_0224FC6C[data_02253A8C], data_0224FC6C[data_02253A8C]);
}
