/* ov03_02242520: "the USB connector is set up" of the Wi-Fi setup screen (scenesetusbcomplete.c of Nintendo's DWC utility); the
 * message stays for 120 frames. Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib_f.h"
#include "ov03_util.h"
#include "ov03_w5lo4.h"

u8 data_02253B30; /* the frames so far */

void func_ov03_02242520(void);
void func_ov03_02242560(void);
void func_ov03_022425E0(void);
void func_ov03_02242624(void);
void func_ov03_02242628(void);
void func_ov03_02242640(void);
void func_ov03_02242670(void);
void func_ov03_022426AC(void);

/* 0x02242748 DWCi_SceneSetUsbComplete */
void func_ov03_02242748(void)
{
    data_02253B30 = 0;
    func_ov03_022426AC();
    func_ov03_02230010(8);
    func_ov03_0222FBB4(0x29);
    func_ov03_02244D90(0x10);
    func_ov03_02233B00(func_ov03_02242670);
}

/* 0x022426AC initGraphics */
void func_ov03_022426AC(void)
{
    func_ov03_0222FCB8("char/xb4Multi.nsc.l", sub_02003294);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x02242670 procInit */
void func_ov03_02242670(void)
{
    func_ov03_0224ADEC(2, 0, 0x15, 8);
    func_ov03_0224BA38(0, 0x15);
    func_ov03_02233B00(func_ov03_02242640);
}

/* 0x02242640 procInit1 */
void func_ov03_02242640(void)
{
    if (func_ov03_0224AECC(0) == 0) {
        func_ov03_02233B00(func_ov03_02242628);
    }
}

/* 0x02242628 procScene */
void func_ov03_02242628(void)
{
    func_ov03_02242520();
    func_ov03_02242624();
}

/* 0x02242624 draw */
void func_ov03_02242624(void)
{
}

/* 0x022425E0 endScene */
void func_ov03_022425E0(void)
{
    func_ov03_0224ADEC(3, 1, 1, 8);
    func_ov03_0224ADEC(3, 0, 0x15, 8);
    func_ov03_02233B00(func_ov03_02242560);
}

/* 0x02242560 endScene1: the connection test comes next */
void func_ov03_02242560(void)
{
    if (func_ov03_0224AECC(1) == 0 && func_ov03_0224AECC(0) == 0) {
        func_ov03_0224B1A0(0);
        func_ov03_0222F998();
        func_ov03_0224B9DC(1, 1);
        func_ov03_0224B9DC(0, 0x15);
        func_ov03_02233AEC(0, 0);
        func_ov03_02233AB0(0, 2);
        func_ov03_02233B00(func_ov03_022424C0);
    }
}

/* 0x02242520 wait */
void func_ov03_02242520(void)
{
    data_02253B30++;
    if (data_02253B30 >= 120) {
        func_ov03_02233B00(func_ov03_022425E0);
    }
}
