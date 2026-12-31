/* ov03_0223517c: "erase the settings?" of the Wi-Fi setup screen (sceneopterase.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib_f.h"
#include "ov03_util.h"

u8 data_02253A88; /* the player has said yes */

void func_ov03_0223517C(void);
void func_ov03_022351A8(void);
void func_ov03_02235204(void);
void func_ov03_022352DC(void);
void func_ov03_0223534C(void);
void func_ov03_02235374(void);
void func_ov03_022353EC(void);
void func_ov03_022353F0(void);
void func_ov03_02235434(void);
void func_ov03_02235450(void);
void func_ov03_02235484(void);
void func_ov03_022354D0(void);
void func_ov03_0223552C(void);

/* 0x022355C8 DWCi_SceneOptErase */
void func_ov03_022355C8(void)
{
    data_02253A88 = FALSE;
    func_ov03_0223552C();
    func_ov03_02230010(0x12);
    func_ov03_0222F9DC(0x3b, -1, 0);
    func_ov03_0222FBB4(0x17);
    func_ov03_02233B00(func_ov03_022354D0);
}

/* 0x0223552C initGraphics */
void func_ov03_0223552C(void)
{
    func_ov03_0222FCB8("char/yb5Multi.nsc.l", sub_02003294);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x022354D0 procInit */
void func_ov03_022354D0(void)
{
    func_ov03_0224ADEC(2, 1, 1, 8);
    func_ov03_0224ADEC(2, 0, 0x15, 8);
    func_ov03_0224BA38(1, 1);
    func_ov03_0224BA38(0, 0x15);
    func_ov03_02233B00(func_ov03_02235484);
}

/* 0x02235484 procInit1 */
void func_ov03_02235484(void)
{
    if (func_ov03_0224AECC(1) == 0 && func_ov03_0224AECC(0) == 0) {
        func_ov03_0222FC30(3);
        func_ov03_02233B00(func_ov03_02235450);
    }
}

/* 0x02235450 procInit2 */
void func_ov03_02235450(void)
{
    if (func_ov03_0222F858() != -2) {
        func_ov03_0222F7E0();
        func_ov03_02233B00(func_ov03_02235434);
    }
}

/* 0x02235434 procScene */
void func_ov03_02235434(void)
{
    func_ov03_022353F0();
    func_ov03_022353EC();
    func_ov03_02235374();
}

/* 0x022353F0 input */
void func_ov03_022353F0(void)
{
    if (func_ov03_0224BF18(1)) {
        func_ov03_0222F838(1);
    }
    if (func_ov03_0224BF18(2)) {
        func_ov03_0222F838(0);
    }
}

/* 0x022353EC draw */
void func_ov03_022353EC(void)
{
}

/* 0x02235374 button */
void func_ov03_02235374(void)
{
    switch (func_ov03_0222F858()) {
    case 0:
        func_ov03_02244D90(7);
        func_ov03_02233B00(func_ov03_0223534C);
        break;
    case 1:
        func_ov03_02244D90(6);
        func_ov03_02246A40(0x18, 0, 1, -1, 0);
        func_ov03_0222F7C8();
        func_ov03_02233B00(func_ov03_022351A8);
        break;
    }
}

/* 0x0223534C endScene */
void func_ov03_0223534C(void)
{
    func_ov03_0222F7C8();
    func_ov03_0224AC50(8);
    func_ov03_02233B00(func_ov03_022352DC);
}

/* 0x022352DC endScene1 */
void func_ov03_022352DC(void)
{
    if (func_ov03_0224AECC(1) == 0) {
        func_ov03_0222F86C();
        if (!data_02253A88) {
            func_ov03_0224ADEC(3, 1, 1, 8);
        }
        func_ov03_0224ADEC(3, 0, 0x15, 8);
        func_ov03_02233B00(func_ov03_02235204);
    }
}

/* 0x02235204 endScene2: the sub screen stays as it is when the settings are erased */
void func_ov03_02235204(void)
{
    if (func_ov03_0224AECC(0) == 0 && (data_02253A88 || func_ov03_0224AECC(1) == 0) && func_ov03_0222F7F8()) {
        func_ov03_0224B1A0(0);
        if (!data_02253A88) {
            func_ov03_0222F998();
            func_ov03_0224B9DC(1, 1);
        }
        func_ov03_0224B9DC(0, 0x15);
        if (!data_02253A88) {
            func_ov03_02233AEC(0, 1);
            func_ov03_02233B00(func_ov03_022364EC);
        } else {
            func_ov03_02233AEC(0, 1);
            func_ov03_02233B00(func_ov03_022358A0);
        }
    }
}

/* 0x022351A8 procConfirm: the answer */
void func_ov03_022351A8(void)
{
    switch (func_ov03_022469E0()) {
    case 1:
        func_ov03_02244D90(14);
        data_02253A88 = TRUE;
        break;
    case 0:
        func_ov03_02244D90(7);
        break;
    default:
        return;
    }
    func_ov03_022469F4();
    func_ov03_02233B00(func_ov03_0223517C);
}

/* 0x0223517C procConfirm1 */
void func_ov03_0223517C(void)
{
    if (!func_ov03_022469C4()) {
        func_ov03_02233B00(func_ov03_0223534C);
    }
}
