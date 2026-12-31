/* ov03_02235618: "the settings are erased" of the Wi-Fi setup screen (sceneopterase1.c of Nintendo's DWC utility): erases them and
 * turns the console off after the button. Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib_f.h"
#include "ov03_util.h"

/* Library functions in arm9 */
void sub_02006bf4(u32 cycles); /* OS_SpinWait */
u32 sub_0200d99c(void); /* PM_ForceToPowerOff */

void func_ov03_02235618(void);
void func_ov03_0223565C(void);
void func_ov03_022356B4(void);
void func_ov03_022356DC(void);
void func_ov03_02235710(void);
void func_ov03_02235714(void);
void func_ov03_02235740(void);
void func_ov03_0223575C(void);
void func_ov03_02235790(void);
void func_ov03_022357C8(void);
void func_ov03_02235804(void);

/* 0x022358A0 the scene */
void func_ov03_022358A0(void)
{
    func_ov03_02235804();
    func_ov03_0222FBB4(0x19);
    func_ov03_0224434C();
    func_ov03_02233B00(func_ov03_022357C8);
}

/* 0x02235804 loads the background */
void func_ov03_02235804(void)
{
    func_ov03_0222FCB8("char/yb5Multi.nsc.l", sub_02003294);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x022357C8 fades in the main screen */
void func_ov03_022357C8(void)
{
    func_ov03_0224ADEC(2, 0, 0x15, 8);
    func_ov03_0224BA38(0, 0x15);
    func_ov03_02233B00(func_ov03_02235790);
}

/* 0x02235790 waits for the fade */
void func_ov03_02235790(void)
{
    if (func_ov03_0224AECC(0) == 0) {
        func_ov03_0222FC30(5);
        func_ov03_02233B00(func_ov03_0223575C);
    }
}

/* 0x0223575C waits for the button at the bottom */
void func_ov03_0223575C(void)
{
    if (func_ov03_0222F858() != -2) {
        func_ov03_0222F7E0();
        func_ov03_02233B00(func_ov03_02235740);
    }
}

/* 0x02235740 the scene's frame */
void func_ov03_02235740(void)
{
    func_ov03_02235714();
    func_ov03_02235710();
    func_ov03_022356DC();
}

/* 0x02235714 input */
void func_ov03_02235714(void)
{
    if (func_ov03_0224BF18(1)) {
        func_ov03_0222F838(0);
    }
}

/* 0x02235710 draw */
void func_ov03_02235710(void)
{
}

/* 0x022356DC button */
void func_ov03_022356DC(void)
{
    if (func_ov03_0222F858() == 0) {
        func_ov03_02244D90(6);
        func_ov03_02233B00(func_ov03_022356B4);
    }
}

/* 0x022356B4 */
void func_ov03_022356B4(void)
{
    func_ov03_0222F7C8();
    func_ov03_0224AC50(8);
    func_ov03_02233B00(func_ov03_0223565C);
}

/* 0x0223565C fades out both screens */
void func_ov03_0223565C(void)
{
    if (func_ov03_0224AECC(1) == 0) {
        func_ov03_0224ADEC(3, 1, 0x3f, 64);
        func_ov03_0224ADEC(3, 0, 0x3f, 64);
        func_ov03_02233B00(func_ov03_02235618);
    }
}

/* 0x02235618 turns the console off */
void func_ov03_02235618(void)
{
    if (func_ov03_0224AECC(1) == 0 && func_ov03_0224AECC(0) == 0) {
        sub_02006bf4(0x1000000);
        sub_0200d99c();
    }
}
