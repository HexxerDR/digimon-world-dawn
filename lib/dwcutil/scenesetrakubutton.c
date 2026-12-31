/* ov03_0223ed1c: the one-touch setup (Rakuraku) of the Wi-Fi setup screen, second step: waits until the access point has answered
 * (scenesetrakubutton.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib_f.h"
#include "ov03_util.h"
#include "ov03_w5lo4.h"

u8 data_02253AF8; /* the step is done; FALSE = ended or failed */

void func_ov03_0223ED1C(void);
void func_ov03_0223ED48(void);
void func_ov03_0223ED80(void);
void func_ov03_0223EE14(void);
void func_ov03_0223EEF4(void);
void func_ov03_0223EF74(void);
void func_ov03_0223EF9C(void);
void func_ov03_0223EFD4(void);
void func_ov03_0223EFD8(void);
void func_ov03_0223F020(void);
void func_ov03_0223F048(void);
void func_ov03_0223F07C(void);
void func_ov03_0223F0B4(void);
void func_ov03_0223F0F0(void);

/* 0x0223F1D0 DWCi_IsFold: the console is closed */
BOOL func_ov03_0223F1D0(void)
{
    if (Ov03DetectFold()) {
        return TRUE;
    }
    return FALSE;
}

/* 0x0223F18C DWCi_SceneSetRakuButton */
void func_ov03_0223F18C(void)
{
    data_02253AF8 = FALSE;
    func_ov03_0223F0F0();
    func_ov03_0222FFF0();
    func_ov03_0222FBB4(0x25);
    func_ov03_0222F1D8(1);
    func_ov03_02233B00(func_ov03_0223F0B4);
}

/* 0x0223F0F0 initGraphics */
void func_ov03_0223F0F0(void)
{
    func_ov03_0222FCB8("char/xb4Multi.nsc.l", sub_02003294);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x0223F0B4 procInit */
void func_ov03_0223F0B4(void)
{
    func_ov03_0224ADEC(2, 0, 0x15, 8);
    func_ov03_0224BA38(0, 0x15);
    func_ov03_02233B00(func_ov03_0223F07C);
}

/* 0x0223F07C procInit1 */
void func_ov03_0223F07C(void)
{
    if (func_ov03_0224AECC(0) == 0) {
        func_ov03_0222FC30(1);
        func_ov03_02233B00(func_ov03_0223F048);
    }
}

/* 0x0223F048 procInit2: waits for the button at the bottom */
void func_ov03_0223F048(void)
{
    if (func_ov03_0222F858() != -2) {
        func_ov03_0222F7E0();
        func_ov03_02233B00(func_ov03_0223F020);
    }
}

/* 0x0223F020 procScene: leaves time to the setup's thread */
void func_ov03_0223F020(void)
{
    sub_02004b48(10);
    func_ov03_0223ED80();
    func_ov03_0223EFD8();
    func_ov03_0223EFD4();
    func_ov03_0223EF9C();
}

/* 0x0223EFD8 input: closing the console counts as the button */
void func_ov03_0223EFD8(void)
{
    if (func_ov03_0224BF18(2)) {
        func_ov03_0222F838(0);
    } else if (func_ov03_0223F1D0()) {
        func_ov03_0222F838(0);
    }
}

/* 0x0223EFD4 draw */
void func_ov03_0223EFD4(void)
{
}

/* 0x0223EF9C button: ends the setup */
void func_ov03_0223EF9C(void)
{
    if (func_ov03_0222F858() == 0) {
        func_ov03_02244D2C();
        func_ov03_02244D90(7);
        func_ov03_02233B00(func_ov03_0223EF74);
    }
}

/* 0x0223EF74 endScene */
void func_ov03_0223EF74(void)
{
    func_ov03_0222F7C8();
    func_ov03_0224AC50(8);
    func_ov03_02233B00(func_ov03_0223EEF4);
}

/* 0x0223EEF4 endScene1 */
void func_ov03_0223EEF4(void)
{
    if (func_ov03_0224AECC(1) == 0) {
        if (!data_02253AF8) {
            func_ov03_0222F86C();
        }
        if (!data_02253AF8) {
            func_ov03_0224ADEC(3, 1, 1, 8);
        }
        func_ov03_0224ADEC(3, 0, 0x15, 8);
        func_ov03_02233B00(func_ov03_0223EE14);
    }
}

/* 0x0223EE14 endScene2 */
void func_ov03_0223EE14(void)
{
    if (func_ov03_0224AECC(0) != 0) {
        return;
    }
    if (!data_02253AF8 && func_ov03_0224AECC(1) != 0) {
        return;
    }
    if (!func_ov03_0222F7F8()) {
        return;
    }
    func_ov03_0222F198();
    func_ov03_0224B1A0(0);
    if (!data_02253AF8) {
        func_ov03_0222F998();
        func_ov03_0224B9DC(1, 1);
    }
    func_ov03_0224B9DC(0, 0x15);
    if (!data_02253AF8) {
        func_ov03_02234724();
        func_ov03_02233AEC(2, 1);
        func_ov03_02233B00(func_ov03_02241A08);
    } else {
        func_ov03_02233AEC(0, 0);
        func_ov03_02233B00(func_ov03_0223F69C);
    }
}

/* 0x0223ED80 checkRaku: what the setup reports */
void func_ov03_0223ED80(void)
{
    switch (func_ov03_02234668()) {
    case 2:
        data_02253AF8 = TRUE;
        func_ov03_02233B00(func_ov03_0223EF74);
        break;
    case 4:
        data_02253AF8 = FALSE;
        func_ov03_02244D2C();
        func_ov03_02244D90(9);
        func_ov03_02246A40(0xd, 1, 1, -1, 0);
        func_ov03_0222F7C8();
        func_ov03_02233B00(func_ov03_0223ED48);
        break;
    }
}

/* 0x0223ED48 procError */
void func_ov03_0223ED48(void)
{
    if (func_ov03_022469E0() == 0) {
        func_ov03_02244D90(6);
        func_ov03_022469F4();
        func_ov03_02233B00(func_ov03_0223ED1C);
    }
}

/* 0x0223ED1C procError1 */
void func_ov03_0223ED1C(void)
{
    if (!func_ov03_022469C4()) {
        func_ov03_02233B00(func_ov03_0223EF74);
    }
}
