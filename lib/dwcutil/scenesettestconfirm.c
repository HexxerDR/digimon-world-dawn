/* ov03_02242280: "the connection will be tested now" of the Wi-Fi setup screen (scenesettestconfirm.c of Nintendo's DWC utility).
 * Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib_f.h"
#include "ov03_util.h"
#include "ov03_w5lo4.h"

void func_ov03_02242280(void);
void func_ov03_022422C8(void);
void func_ov03_02242308(void);
void func_ov03_0224230C(void);
void func_ov03_02242310(void);
void func_ov03_02242358(void);
void func_ov03_022423E0(void);
void func_ov03_0224243C(void);

/* 0x022424C0 DWCi_SceneSetTestConfirm: from 1 = after AOSS or the one-touch setup, 2 = after the USB connector */
void func_ov03_022424C0(void)
{
    s32 from;

    func_ov03_022440B4();
    func_ov03_02233A88(0, &from);
    func_ov03_0224243C();
    func_ov03_0222F9DC(0x31, -1, 0);
    if (from != 2) {
        func_ov03_0222FFF0();
    }
    if (from == 1) {
        func_ov03_02244680();
    }
    func_ov03_02233B00(func_ov03_022423E0);
}

/* 0x0224243C initGraphics */
void func_ov03_0224243C(void)
{
    func_ov03_0222FCB8("char/xb4None.nsc.l", sub_02003294);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x022423E0 procInit */
void func_ov03_022423E0(void)
{
    func_ov03_0224ADEC(2, 1, 1, 8);
    func_ov03_0224ADEC(2, 0, 0x14, 8);
    func_ov03_0224BA38(1, 1);
    func_ov03_0224BA38(0, 0x14);
    func_ov03_02233B00(func_ov03_02242358);
}

/* 0x02242358 procInit1: the message depends on where the player comes from */
void func_ov03_02242358(void)
{
    s32 messages[3] = { 0x2b, 0x2b, 0x49 };
    s32 from;

    if (func_ov03_0224AECC(1) == 0 && func_ov03_0224AECC(0) == 0) {
        func_ov03_02233A88(0, &from);
        func_ov03_02246A40(messages[from], 1, 1, -1, 0);
        func_ov03_02233B00(func_ov03_02242310);
    }
}

/* 0x02242310 procScene */
void func_ov03_02242310(void)
{
    func_ov03_0224230C();
    func_ov03_02242308();
    if (func_ov03_022469E0() == 0) {
        func_ov03_02244D90(6);
        func_ov03_022469F4();
        func_ov03_02244D90(6);
        func_ov03_02233B00(func_ov03_022422C8);
    }
}

/* 0x0224230C draw */
void func_ov03_0224230C(void)
{
}

/* 0x02242308 input */
void func_ov03_02242308(void)
{
}

/* 0x022422C8 endScene */
void func_ov03_022422C8(void)
{
    if (!func_ov03_022469C4()) {
        func_ov03_0224ADEC(3, 0, 0x14, 8);
        func_ov03_02233B00(func_ov03_02242280);
    }
}

/* 0x02242280 endScene1 */
void func_ov03_02242280(void)
{
    if (func_ov03_0224AECC(0) == 0) {
        func_ov03_0224B9DC(0, 0x14);
        func_ov03_02233AEC(0, 1);
        func_ov03_02233B00(func_ov03_02241F0C);
    }
}
