/* ov03_02237430: "the move of the settings has failed, try again?" of the Wi-Fi setup screen (sceneoptmovfailure.c of Nintendo's
 * DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib_f.h"
#include "ov03_util.h"
#include "ov03_w5lo3.h"

u8 data_02253AAC; /* the player has said yes */
u8 data_02253AA8; /* there is a message on the sub screen */

void func_ov03_02237430(void);
void func_ov03_022374F8(void);
void func_ov03_02237568(void);
void func_ov03_02237590(void);
void func_ov03_022375F4(void);
void func_ov03_022375F8(void);
void func_ov03_0223763C(void);
void func_ov03_02237658(void);
void func_ov03_0223769C(void);
void func_ov03_022376E8(void);
void func_ov03_02237758(void);

/* 0x022377F4 DWCi_SceneOptMovFailure */
void func_ov03_022377F4(void)
{
    func_ov03_02237758();
    func_ov03_0222FBB4(0x20);
    data_02253AA8 = func_ov03_0222F9DC(0x3c, -1, 0);
    func_ov03_02233B00(func_ov03_022376E8);
}

/* 0x02237758 initGraphics */
void func_ov03_02237758(void)
{
    func_ov03_0222FCB8("char/yb5Multi.nsc.l", sub_02003294);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x022376E8 procInit */
void func_ov03_022376E8(void)
{
    func_ov03_0224ADEC(2, 0, 0x15, 8);
    func_ov03_0224BA38(0, 0x15);
    if (data_02253AA8) {
        func_ov03_0224ADEC(2, 1, 1, 8);
        func_ov03_0224BA38(1, 1);
    }
    func_ov03_02233B00(func_ov03_0223769C);
}

/* 0x0223769C procInit1 */
void func_ov03_0223769C(void)
{
    if (func_ov03_0224AECC(1) == 0 && func_ov03_0224AECC(0) == 0) {
        func_ov03_0222FC30(3);
        func_ov03_02233B00(func_ov03_02237658);
    }
}

/* 0x02237658 procInit2: waits for the buttons at the bottom and the end of the move */
void func_ov03_02237658(void)
{
    if (func_ov03_0222F858() != -2 && func_ov03_022344A0()) {
        func_ov03_0222F7E0();
        func_ov03_02233B00(func_ov03_0223763C);
    }
}

/* 0x0223763C procScene */
void func_ov03_0223763C(void)
{
    func_ov03_022375F8();
    func_ov03_022375F4();
    func_ov03_02237590();
}

/* 0x022375F8 input */
void func_ov03_022375F8(void)
{
    if (func_ov03_0224BF18(1)) {
        func_ov03_0222F838(1);
    }
    if (func_ov03_0224BF18(2)) {
        func_ov03_0222F838(0);
    }
}

/* 0x022375F4 draw */
void func_ov03_022375F4(void)
{
}

/* 0x02237590 button: 0 = no, 1 = yes */
void func_ov03_02237590(void)
{
    switch (func_ov03_0222F858()) {
    case 1:
        data_02253AAC = TRUE;
        func_ov03_02244D90(6);
        break;
    case 0:
        data_02253AAC = FALSE;
        func_ov03_02244D90(7);
        break;
    default:
        return;
    }
    func_ov03_02233B00(func_ov03_02237568);
}

/* 0x02237568 endScene */
void func_ov03_02237568(void)
{
    func_ov03_0222F7C8();
    func_ov03_0224AC50(8);
    func_ov03_02233B00(func_ov03_022374F8);
}

/* 0x022374F8 endScene1 */
void func_ov03_022374F8(void)
{
    if (func_ov03_0224AECC(1) == 0) {
        func_ov03_0222F86C();
        if (!data_02253AAC) {
            func_ov03_0224ADEC(3, 1, 1, 8);
        }
        func_ov03_0224ADEC(3, 0, 0x15, 8);
        func_ov03_02233B00(func_ov03_02237430);
    }
}

/* 0x02237430 endScene2 */
void func_ov03_02237430(void)
{
    if (func_ov03_0224AECC(1) == 0 && func_ov03_0224AECC(0) == 0 && func_ov03_0222F7F8()) {
        func_ov03_0224B1A0(0);
        if (!data_02253AAC) {
            func_ov03_0222F998();
            func_ov03_0224B9DC(1, 1);
        }
        func_ov03_0224B9DC(0, 0x15);
        if (!data_02253AAC) {
            func_ov03_02233AEC(0, 1);
            func_ov03_02233B00(func_ov03_022364EC);
        } else {
            func_ov03_02233AEC(0, 1);
            func_ov03_02233B00(func_ov03_022380E8);
        }
    }
}
