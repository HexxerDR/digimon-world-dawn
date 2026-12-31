/* ov03_02236b50: what the player has to do before the settings can be moved, on the Wi-Fi setup screen (sceneoptmovconfirm.c of
 * Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "ov03_util.h"
#include "ov03_w5lo3.h"

void func_ov03_02236B50(void);
void func_ov03_02236BB0(void);
void func_ov03_02236BF8(void);
void func_ov03_02236C20(void);
void func_ov03_02236C54(void);
void func_ov03_02236C58(void);
void func_ov03_02236C84(void);
void func_ov03_02236CA0(void);
void func_ov03_02236CD4(void);
void func_ov03_02236D20(void);
void func_ov03_02236D5C(void);

/* 0x02236DD8 DWCi_SceneOptMovConfirm */
void func_ov03_02236DD8(void)
{
    func_ov03_02236D5C();
    func_ov03_0222FBB4(0x1a);
    func_ov03_02233B00(func_ov03_02236D20);
}

/* 0x02236D5C initGraphics */
void func_ov03_02236D5C(void)
{
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x02236D20 procInit */
void func_ov03_02236D20(void)
{
    func_ov03_0224ADEC(2, 0, 0x15, 8);
    func_ov03_0224BA38(0, 0x15);
    func_ov03_02233B00(func_ov03_02236CD4);
}

/* 0x02236CD4 procInit1 */
void func_ov03_02236CD4(void)
{
    if (func_ov03_0224AECC(1) == 0 && func_ov03_0224AECC(0) == 0) {
        func_ov03_0222FC30(4);
        func_ov03_02233B00(func_ov03_02236CA0);
    }
}

/* 0x02236CA0 procInit2: waits for the button at the bottom */
void func_ov03_02236CA0(void)
{
    if (func_ov03_0222F858() != -2) {
        func_ov03_0222F7E0();
        func_ov03_02233B00(func_ov03_02236C84);
    }
}

/* 0x02236C84 procScene */
void func_ov03_02236C84(void)
{
    func_ov03_02236C58();
    func_ov03_02236C54();
    func_ov03_02236C20();
}

/* 0x02236C58 input */
void func_ov03_02236C58(void)
{
    if (func_ov03_0224BF18(1)) {
        func_ov03_0222F838(0);
    }
}

/* 0x02236C54 draw */
void func_ov03_02236C54(void)
{
}

/* 0x02236C20 button */
void func_ov03_02236C20(void)
{
    if (func_ov03_0222F858() == 0) {
        func_ov03_02244D90(6);
        func_ov03_02233B00(func_ov03_02236BF8);
    }
}

/* 0x02236BF8 endScene */
void func_ov03_02236BF8(void)
{
    func_ov03_0222F7C8();
    func_ov03_0224AC50(8);
    func_ov03_02233B00(func_ov03_02236BB0);
}

/* 0x02236BB0 endScene1 */
void func_ov03_02236BB0(void)
{
    if (func_ov03_0224AECC(1) == 0) {
        func_ov03_0222F86C();
        func_ov03_0224ADEC(3, 0, 0x15, 8);
        func_ov03_02233B00(func_ov03_02236B50);
    }
}

/* 0x02236B50 endScene2 */
void func_ov03_02236B50(void)
{
    if (func_ov03_0224AECC(0) == 0 && func_ov03_0222F7F8()) {
        func_ov03_0224B1A0(0);
        func_ov03_0224B9DC(0, 0x15);
        func_ov03_02233AEC(0, 1);
        func_ov03_02233B00(func_ov03_022380E8);
    }
}
