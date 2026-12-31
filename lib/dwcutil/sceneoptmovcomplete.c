/* ov03_022368c0: the settings were sent to the other console, on the Wi-Fi setup screen (sceneoptmovcomplete.c of Nintendo's DWC
 * utility): turns the console off after the button. Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "ov03_util.h"
#include "ov03_w5lo3.h"

/* Library functions in arm9 */
void sub_02006bf4(u32 cycles); /* OS_SpinWait */
u32 sub_0200d99c(void); /* PM_ForceToPowerOff */

void func_ov03_022368C0(void);
void func_ov03_02236904(void);
void func_ov03_0223695C(void);
void func_ov03_02236984(void);
void func_ov03_022369B8(void);
void func_ov03_022369BC(void);
void func_ov03_022369E8(void);
void func_ov03_02236A04(void);
void func_ov03_02236A38(void);
void func_ov03_02236A70(void);
void func_ov03_02236AAC(void);

/* 0x02236B28 DWCi_SceneOptMovComplete */
void func_ov03_02236B28(void)
{
    func_ov03_02236AAC();
    func_ov03_0222FBB4(0x1f);
    func_ov03_02233B00(func_ov03_02236A70);
}

/* 0x02236AAC initGraphics */
void func_ov03_02236AAC(void)
{
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x02236A70 procInit */
void func_ov03_02236A70(void)
{
    func_ov03_0224ADEC(2, 0, 0x15, 8);
    func_ov03_0224BA38(0, 0x15);
    func_ov03_02233B00(func_ov03_02236A38);
}

/* 0x02236A38 procInit1 */
void func_ov03_02236A38(void)
{
    if (func_ov03_0224AECC(0) == 0) {
        func_ov03_0222FC30(5);
        func_ov03_02233B00(func_ov03_02236A04);
    }
}

/* 0x02236A04 procInit2: waits for the button at the bottom */
void func_ov03_02236A04(void)
{
    if (func_ov03_0222F858() != -2) {
        func_ov03_0222F7E0();
        func_ov03_02233B00(func_ov03_022369E8);
    }
}

/* 0x022369E8 procScene */
void func_ov03_022369E8(void)
{
    func_ov03_022369BC();
    func_ov03_022369B8();
    func_ov03_02236984();
}

/* 0x022369BC input */
void func_ov03_022369BC(void)
{
    if (func_ov03_0224BF18(1)) {
        func_ov03_0222F838(0);
    }
}

/* 0x022369B8 draw */
void func_ov03_022369B8(void)
{
}

/* 0x02236984 button */
void func_ov03_02236984(void)
{
    if (func_ov03_0222F858() == 0) {
        func_ov03_02244D90(6);
        func_ov03_02233B00(func_ov03_0223695C);
    }
}

/* 0x0223695C endScene */
void func_ov03_0223695C(void)
{
    func_ov03_0222F7C8();
    func_ov03_0224AC50(8);
    func_ov03_02233B00(func_ov03_02236904);
}

/* 0x02236904 endScene1 */
void func_ov03_02236904(void)
{
    if (func_ov03_0224AECC(1) == 0) {
        func_ov03_0224ADEC(3, 1, 0x3f, 0x40);
        func_ov03_0224ADEC(3, 0, 0x3f, 0x40);
        func_ov03_02233B00(func_ov03_022368C0);
    }
}

/* 0x022368C0 endScene2: turns the console off */
void func_ov03_022368C0(void)
{
    if (func_ov03_0224AECC(1) == 0 && func_ov03_0224AECC(0) == 0) {
        sub_02006bf4(0x1000000);
        sub_0200d99c();
    }
}
