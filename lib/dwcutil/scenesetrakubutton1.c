/* ov03_0223f1f0: the one-touch setup (Rakuraku) of the Wi-Fi setup screen, last step: waits for the settings of the access point
 * (scenesetrakubutton1.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib_f.h"
#include "ov03_util.h"
#include "ov03_w5lo4.h"

u8 data_02253AFC; /* the settings came; FALSE = ended or failed */

void func_ov03_0223F1F0(void);
void func_ov03_0223F21C(void);
void func_ov03_0223F254(void);
void func_ov03_0223F340(void);
void func_ov03_0223F414(void);
void func_ov03_0223F484(void);
void func_ov03_0223F4AC(void);
void func_ov03_0223F4E4(void);
void func_ov03_0223F4E8(void);
void func_ov03_0223F530(void);
void func_ov03_0223F558(void);
void func_ov03_0223F58C(void);
void func_ov03_0223F5C4(void);
void func_ov03_0223F600(void);

/* 0x0223F6E0 DWCi_IsFold: the console is closed */
BOOL func_ov03_0223F6E0(void)
{
    if (Ov03DetectFold()) {
        return TRUE;
    }
    return FALSE;
}

/* 0x0223F69C DWCi_SceneSetRakuButton1 */
void func_ov03_0223F69C(void)
{
    data_02253AFC = FALSE;
    func_ov03_0223F600();
    func_ov03_0222FFF0();
    func_ov03_0222FBB4(0x2a);
    func_ov03_0222F1D8(2);
    func_ov03_02233B00(func_ov03_0223F5C4);
}

/* 0x0223F600 initGraphics */
void func_ov03_0223F600(void)
{
    func_ov03_0222FCB8("char/xb4Multi.nsc.l", sub_02003294);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x0223F5C4 procInit */
void func_ov03_0223F5C4(void)
{
    func_ov03_0224ADEC(2, 0, 0x15, 8);
    func_ov03_0224BA38(0, 0x15);
    func_ov03_02233B00(func_ov03_0223F58C);
}

/* 0x0223F58C procInit1 */
void func_ov03_0223F58C(void)
{
    if (func_ov03_0224AECC(0) == 0) {
        func_ov03_0222FC30(1);
        func_ov03_02233B00(func_ov03_0223F558);
    }
}

/* 0x0223F558 procInit2: waits for the button at the bottom */
void func_ov03_0223F558(void)
{
    if (func_ov03_0222F858() != -2) {
        func_ov03_0222F7E0();
        func_ov03_02233B00(func_ov03_0223F530);
    }
}

/* 0x0223F530 procScene: leaves time to the setup's thread */
void func_ov03_0223F530(void)
{
    sub_02004b48(10);
    func_ov03_0223F254();
    func_ov03_0223F4E8();
    func_ov03_0223F4E4();
    func_ov03_0223F4AC();
}

/* 0x0223F4E8 input: closing the console counts as the button */
void func_ov03_0223F4E8(void)
{
    if (func_ov03_0224BF18(2)) {
        func_ov03_0222F838(0);
    } else if (func_ov03_0223F6E0()) {
        func_ov03_0222F838(0);
    }
}

/* 0x0223F4E4 draw */
void func_ov03_0223F4E4(void)
{
}

/* 0x0223F4AC button: ends the setup */
void func_ov03_0223F4AC(void)
{
    if (func_ov03_0222F858() == 0) {
        func_ov03_02244D2C();
        func_ov03_02244D90(7);
        func_ov03_02233B00(func_ov03_0223F484);
    }
}

/* 0x0223F484 endScene */
void func_ov03_0223F484(void)
{
    func_ov03_0222F7C8();
    func_ov03_0224AC50(8);
    func_ov03_02233B00(func_ov03_0223F414);
}

/* 0x0223F414 endScene1 */
void func_ov03_0223F414(void)
{
    if (func_ov03_0224AECC(1) == 0) {
        func_ov03_0222F86C();
        if (!data_02253AFC) {
            func_ov03_0224ADEC(3, 1, 1, 8);
        }
        func_ov03_0224ADEC(3, 0, 0x15, 8);
        func_ov03_02233B00(func_ov03_0223F340);
    }
}

/* 0x0223F340 endScene2 */
void func_ov03_0223F340(void)
{
    if (func_ov03_0224AECC(0) != 0) {
        return;
    }
    if (!data_02253AFC && func_ov03_0224AECC(1) != 0) {
        return;
    }
    if (!func_ov03_0222F7F8()) {
        return;
    }
    func_ov03_0222F198();
    func_ov03_0224B1A0(0);
    if (!data_02253AFC) {
        func_ov03_0222F998();
        func_ov03_0224B9DC(1, 1);
    }
    func_ov03_02234724();
    if (!data_02253AFC) {
        func_ov03_02233AEC(2, 1);
        func_ov03_02233B00(func_ov03_02241A08);
    } else {
        func_ov03_02233AEC(0, 0);
        func_ov03_02233B00(func_ov03_0223F928);
    }
}

/* 0x0223F254 checkRaku: what the setup reports; settings with a WEP key or none are taken into the connection being edited */
void func_ov03_0223F254(void)
{
    switch (func_ov03_02234668()) {
    case 3:
        data_02253AFC = TRUE;
        func_ov03_02244D2C();
        func_ov03_0223463C();
        func_ov03_02233B00(func_ov03_0223F484);
        break;
    case 4:
        data_02253AFC = FALSE;
        func_ov03_02244D2C();
        func_ov03_02244D90(9);
        func_ov03_02246A40(0xd, 1, 1, -1, 0);
        func_ov03_0222F7C8();
        func_ov03_02233B00(func_ov03_0223F21C);
        break;
    case 5:
        data_02253AFC = FALSE;
        func_ov03_02244D2C();
        func_ov03_02244D90(0x12);
        func_ov03_02246A40(0xe, 1, 1, -1, 0);
        func_ov03_0222F7C8();
        func_ov03_02233B00(func_ov03_0223F21C);
        break;
    }
}

/* 0x0223F21C procError */
void func_ov03_0223F21C(void)
{
    if (func_ov03_022469E0() == 0) {
        func_ov03_02244D90(6);
        func_ov03_022469F4();
        func_ov03_02233B00(func_ov03_0223F1F0);
    }
}

/* 0x0223F1F0 procError1 */
void func_ov03_0223F1F0(void)
{
    if (!func_ov03_022469C4()) {
        func_ov03_02233B00(func_ov03_0223F484);
    }
}
