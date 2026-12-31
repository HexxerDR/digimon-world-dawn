/* ov03_0223f96c: the one-touch setup (Rakuraku) of the Wi-Fi setup screen, first step: starts it and waits for the access point
 * (scenesetrakuready.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib_f.h"
#include "ov03_util.h"
#include "ov03_w5lo4.h"

u8 data_02253B04; /* the step is done; FALSE = ended or failed */

void func_ov03_0223F96C(void);
void func_ov03_0223F998(void);
void func_ov03_0223F9D0(void);
void func_ov03_0223FA64(void);
void func_ov03_0223FB44(void);
void func_ov03_0223FBC4(void);
void func_ov03_0223FBEC(void);
void func_ov03_0223FC24(void);
void func_ov03_0223FC28(void);
void func_ov03_0223FC70(void);
void func_ov03_0223FC98(void);
void func_ov03_0223FCCC(void);
void func_ov03_0223FD1C(void);
void func_ov03_0223FD78(void);

/* 0x0223FEA0 DWCi_IsFold: the console is closed */
BOOL func_ov03_0223FEA0(void)
{
    if (Ov03DetectFold()) {
        return TRUE;
    }
    return FALSE;
}

/* 0x0223FE3C DWCi_SceneSetRakuReady */
void func_ov03_0223FE3C(void)
{
    data_02253B04 = FALSE;
    func_ov03_0223FD78();
    func_ov03_0222FFF0();
    func_ov03_0222F9DC(0x37, -1, 0);
    func_ov03_0222FC68(2);
    func_ov03_0222FBB4(0x24);
    func_ov03_0222F1D8(0);
    func_ov03_02244D90(0xb);
    func_ov03_02233B00(func_ov03_0223FD1C);
}

/* 0x0223FD78 initGraphics */
void func_ov03_0223FD78(void)
{
    func_ov03_0222FCB8("char/jbBgStep3.ncg.l", sub_02002f54);
    func_ov03_0222FCB8("char/ybBgStep3.ncl.l", sub_02003758);
    func_ov03_0222FCB8("char/xb4Multi.nsc.l", sub_02003294);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x0223FD1C procInit */
void func_ov03_0223FD1C(void)
{
    func_ov03_0224ADEC(2, 1, 1, 8);
    func_ov03_0224ADEC(2, 0, 0x15, 8);
    func_ov03_0224BA38(1, 1);
    func_ov03_0224BA38(0, 0x15);
    func_ov03_02233B00(func_ov03_0223FCCC);
}

/* 0x0223FCCC procInit1: starts the setup */
void func_ov03_0223FCCC(void)
{
    if (func_ov03_0224AECC(1) == 0 && func_ov03_0224AECC(0) == 0) {
        func_ov03_02234750();
        func_ov03_0222FC30(1);
        func_ov03_02233B00(func_ov03_0223FC98);
    }
}

/* 0x0223FC98 procInit2: waits for the button at the bottom */
void func_ov03_0223FC98(void)
{
    if (func_ov03_0222F858() != -2) {
        func_ov03_0222F7E0();
        func_ov03_02233B00(func_ov03_0223FC70);
    }
}

/* 0x0223FC70 procScene: leaves time to the setup's thread */
void func_ov03_0223FC70(void)
{
    sub_02004b48(10);
    func_ov03_0223F9D0();
    func_ov03_0223FC28();
    func_ov03_0223FC24();
    func_ov03_0223FBEC();
}

/* 0x0223FC28 input: closing the console counts as the button */
void func_ov03_0223FC28(void)
{
    if (func_ov03_0224BF18(2)) {
        func_ov03_0222F838(0);
    } else if (func_ov03_0223FEA0()) {
        func_ov03_0222F838(0);
    }
}

/* 0x0223FC24 draw */
void func_ov03_0223FC24(void)
{
}

/* 0x0223FBEC button: ends the setup */
void func_ov03_0223FBEC(void)
{
    if (func_ov03_0222F858() == 0) {
        func_ov03_02244D2C();
        func_ov03_02244D90(7);
        func_ov03_02233B00(func_ov03_0223FBC4);
    }
}

/* 0x0223FBC4 endScene */
void func_ov03_0223FBC4(void)
{
    func_ov03_0222F7C8();
    func_ov03_0224AC50(8);
    func_ov03_02233B00(func_ov03_0223FB44);
}

/* 0x0223FB44 endScene1 */
void func_ov03_0223FB44(void)
{
    if (func_ov03_0224AECC(1) == 0) {
        if (!data_02253B04) {
            func_ov03_0222F86C();
        }
        if (!data_02253B04) {
            func_ov03_0224ADEC(3, 1, 1, 8);
        }
        func_ov03_0224ADEC(3, 0, 0x14, 8);
        func_ov03_02233B00(func_ov03_0223FA64);
    }
}

/* 0x0223FA64 endScene2 */
void func_ov03_0223FA64(void)
{
    if (func_ov03_0224AECC(0) != 0) {
        return;
    }
    if (!data_02253B04 && func_ov03_0224AECC(1) != 0) {
        return;
    }
    if (!func_ov03_0222F7F8()) {
        return;
    }
    func_ov03_0222F198();
    func_ov03_0224B1A0(0);
    if (!data_02253B04) {
        func_ov03_0222F998();
        func_ov03_0224B9DC(1, 1);
    }
    func_ov03_0224B9DC(0, 0x15);
    if (!data_02253B04) {
        func_ov03_02234724();
        func_ov03_02233AEC(2, 1);
        func_ov03_02233B00(func_ov03_02241A08);
    } else {
        func_ov03_02233AEC(0, 0);
        func_ov03_02233B00(func_ov03_0223F18C);
    }
}

/* 0x0223F9D0 checkRaku: what the setup reports */
void func_ov03_0223F9D0(void)
{
    switch (func_ov03_02234668()) {
    case 1:
        data_02253B04 = TRUE;
        func_ov03_02233B00(func_ov03_0223FBC4);
        break;
    case 4:
        data_02253B04 = FALSE;
        func_ov03_02244D2C();
        func_ov03_02244D90(9);
        func_ov03_02246A40(0xd, 1, 1, -1, 0);
        func_ov03_0222F7C8();
        func_ov03_02233B00(func_ov03_0223F998);
        break;
    }
}

/* 0x0223F998 procError */
void func_ov03_0223F998(void)
{
    if (func_ov03_022469E0() == 0) {
        func_ov03_02244D90(6);
        func_ov03_022469F4();
        func_ov03_02233B00(func_ov03_0223F96C);
    }
}

/* 0x0223F96C procError1 */
void func_ov03_0223F96C(void)
{
    if (!func_ov03_022469C4()) {
        func_ov03_02233B00(func_ov03_0223FBC4);
    }
}
