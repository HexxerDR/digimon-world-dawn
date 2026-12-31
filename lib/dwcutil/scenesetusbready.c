/* ov03_02242790: "set up the Nintendo Wi-Fi USB Connector?" of the Wi-Fi setup screen (scenesetusbready.c of Nintendo's DWC utility).
 * Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib_f.h"
#include "ov03_util.h"
#include "ov03_w5lo4.h"

u8 data_02253B34; /* the player has said yes */

void func_ov03_02242790(void);
void func_ov03_02242868(void);
void func_ov03_022428D8(void);
void func_ov03_02242900(void);
void func_ov03_0224295C(void);
void func_ov03_02242960(void);
void func_ov03_022429A4(void);
void func_ov03_022429C0(void);
void func_ov03_022429F4(void);
void func_ov03_02242A40(void);
void func_ov03_02242A9C(void);

/* 0x02242B60 DWCi_SceneSetUsbReady */
void func_ov03_02242B60(void)
{
    data_02253B34 = FALSE;
    func_ov03_02242A9C();
    func_ov03_02230010(8);
    func_ov03_0222F9DC(0x38, -1, 0);
    func_ov03_0222FC68(1);
    func_ov03_0222FBB4(0x27);
    func_ov03_02233B00(func_ov03_02242A40);
}

/* 0x02242A9C initGraphics */
void func_ov03_02242A9C(void)
{
    func_ov03_0222FCB8("char/jbBgStep2.ncg.l", sub_02002f54);
    func_ov03_0222FCB8("char/ybBgStep2.ncl.l", sub_02003758);
    func_ov03_0222FCB8("char/xb3Multi.nsc.l", sub_02003294);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x02242A40 procInit */
void func_ov03_02242A40(void)
{
    func_ov03_0224ADEC(2, 1, 1, 8);
    func_ov03_0224ADEC(2, 0, 0x15, 8);
    func_ov03_0224BA38(1, 1);
    func_ov03_0224BA38(0, 0x15);
    func_ov03_02233B00(func_ov03_022429F4);
}

/* 0x022429F4 procInit1 */
void func_ov03_022429F4(void)
{
    if (func_ov03_0224AECC(1) == 0 && func_ov03_0224AECC(0) == 0) {
        func_ov03_0222FC30(6);
        func_ov03_02233B00(func_ov03_022429C0);
    }
}

/* 0x022429C0 procInit2: waits for the buttons at the bottom */
void func_ov03_022429C0(void)
{
    if (func_ov03_0222F858() != -2) {
        func_ov03_0222F7E0();
        func_ov03_02233B00(func_ov03_022429A4);
    }
}

/* 0x022429A4 procScene */
void func_ov03_022429A4(void)
{
    func_ov03_02242960();
    func_ov03_0224295C();
    func_ov03_02242900();
}

/* 0x02242960 input */
void func_ov03_02242960(void)
{
    if (func_ov03_0224BF18(1)) {
        func_ov03_0222F838(1);
    }
    if (func_ov03_0224BF18(2)) {
        func_ov03_0222F838(0);
    }
}

/* 0x0224295C draw */
void func_ov03_0224295C(void)
{
}

/* 0x02242900 button */
void func_ov03_02242900(void)
{
    switch (func_ov03_0222F858()) {
    case 0:
        func_ov03_02244D90(7);
        break;
    case 1:
        func_ov03_02244D90(6);
        data_02253B34 = TRUE;
        break;
    default:
        return;
    }
    func_ov03_02233B00(func_ov03_022428D8);
}

/* 0x022428D8 endScene */
void func_ov03_022428D8(void)
{
    func_ov03_0222F7C8();
    func_ov03_0224AC50(8);
    func_ov03_02233B00(func_ov03_02242868);
}

/* 0x02242868 endScene1 */
void func_ov03_02242868(void)
{
    if (func_ov03_0224AECC(1) == 0) {
        func_ov03_0222F86C();
        if (!data_02253B34) {
            func_ov03_0224ADEC(3, 1, 1, 8);
        }
        func_ov03_0224ADEC(3, 0, 0x15, 8);
        func_ov03_02233B00(func_ov03_02242790);
    }
}

/* 0x02242790 endScene2 */
void func_ov03_02242790(void)
{
    if (func_ov03_0224AECC(0) != 0) {
        return;
    }
    if (!data_02253B34 && func_ov03_0224AECC(1) != 0) {
        return;
    }
    if (!func_ov03_0222F7F8()) {
        return;
    }
    func_ov03_0224B1A0(0);
    if (!data_02253B34) {
        func_ov03_0222F998();
        func_ov03_0224B9DC(1, 1);
    }
    func_ov03_0224B9DC(0, 0x15);
    if (!data_02253B34) {
        func_ov03_02233AEC(2, 1);
        func_ov03_02233B00(func_ov03_02241258);
    } else {
        func_ov03_02233AEC(2, 1);
        func_ov03_02233B00(func_ov03_022431E0);
    }
}
