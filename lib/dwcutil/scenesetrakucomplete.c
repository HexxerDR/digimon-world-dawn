/* ov03_0223f700: "the one-touch setup is done" of the Wi-Fi setup screen (scenesetrakucomplete.c of Nintendo's DWC utility); the
 * message stays for 120 frames. Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib_f.h"
#include "ov03_util.h"
#include "ov03_w5lo4.h"

u8 data_02253B00; /* the frames so far */

void func_ov03_0223F700(void);
void func_ov03_0223F740(void);
void func_ov03_0223F7C0(void);
void func_ov03_0223F804(void);
void func_ov03_0223F808(void);
void func_ov03_0223F820(void);
void func_ov03_0223F850(void);
void func_ov03_0223F88C(void);

/* 0x0223F928 DWCi_SceneSetRakuComplete */
void func_ov03_0223F928(void)
{
    data_02253B00 = 0;
    func_ov03_0223F88C();
    func_ov03_0222FFF0();
    func_ov03_0222FBB4(0x26);
    func_ov03_02244D90(0x10);
    func_ov03_02233B00(func_ov03_0223F850);
}

/* 0x0223F88C initGraphics */
void func_ov03_0223F88C(void)
{
    func_ov03_0222FCB8("char/xb4Multi.nsc.l", sub_02003294);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x0223F850 procInit */
void func_ov03_0223F850(void)
{
    func_ov03_0224ADEC(2, 0, 0x15, 8);
    func_ov03_0224BA38(0, 0x15);
    func_ov03_02233B00(func_ov03_0223F820);
}

/* 0x0223F820 procInit1 */
void func_ov03_0223F820(void)
{
    if (func_ov03_0224AECC(0) == 0) {
        func_ov03_02233B00(func_ov03_0223F808);
    }
}

/* 0x0223F808 procScene */
void func_ov03_0223F808(void)
{
    func_ov03_0223F700();
    func_ov03_0223F804();
}

/* 0x0223F804 draw */
void func_ov03_0223F804(void)
{
}

/* 0x0223F7C0 endScene */
void func_ov03_0223F7C0(void)
{
    func_ov03_0224ADEC(3, 1, 1, 8);
    func_ov03_0224ADEC(3, 0, 0x15, 8);
    func_ov03_02233B00(func_ov03_0223F740);
}

/* 0x0223F740 endScene1 */
void func_ov03_0223F740(void)
{
    if (func_ov03_0224AECC(1) == 0 && func_ov03_0224AECC(0) == 0) {
        func_ov03_0224B1A0(0);
        func_ov03_0222F998();
        func_ov03_0224B9DC(1, 1);
        func_ov03_0224B9DC(0, 0x15);
        func_ov03_02233AEC(0, 0);
        func_ov03_02233AB0(0, 1);
        func_ov03_02233B00(func_ov03_022424C0);
    }
}

/* 0x0223F700 wait */
void func_ov03_0223F700(void)
{
    data_02253B00++;
    if (data_02253B00 >= 120) {
        func_ov03_02233B00(func_ov03_0223F7C0);
    }
}
