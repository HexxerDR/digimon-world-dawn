/* ov03_022371e4: the other console has ended the move of the settings, on the Wi-Fi setup screen (sceneoptmovdisconnect.c of
 * Nintendo's DWC utility); the message stays for 120 frames. Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib_f.h"
#include "ov03_util.h"
#include "ov03_w5lo3.h"

u8 data_02253AA4; /* the frames so far */

void func_ov03_022371E4(void);
void func_ov03_02237224(void);
void func_ov03_02237298(void);
void func_ov03_022372DC(void);
void func_ov03_022372E0(void);
void func_ov03_022372F8(void);
void func_ov03_02237338(void);
void func_ov03_02237374(void);

/* 0x022373F8 DWCi_SceneOptMovDisconnect */
void func_ov03_022373F8(void)
{
    data_02253AA4 = 0;
    func_ov03_02237374();
    func_ov03_0222FBB4(0x21);
    func_ov03_02233B00(func_ov03_02237338);
}

/* 0x02237374 initGraphics */
void func_ov03_02237374(void)
{
    func_ov03_0222FCB8("char/yb5Multi.nsc.l", sub_02003294);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x02237338 procInit */
void func_ov03_02237338(void)
{
    func_ov03_0224ADEC(2, 0, 0x15, 8);
    func_ov03_0224BA38(0, 0x15);
    func_ov03_02233B00(func_ov03_022372F8);
}

/* 0x022372F8 procInit1 */
void func_ov03_022372F8(void)
{
    if (func_ov03_0224AECC(0) == 0 && func_ov03_022344A0()) {
        func_ov03_02233B00(func_ov03_022372E0);
    }
}

/* 0x022372E0 procScene */
void func_ov03_022372E0(void)
{
    func_ov03_022371E4();
    func_ov03_022372DC();
}

/* 0x022372DC draw */
void func_ov03_022372DC(void)
{
}

/* 0x02237298 endScene */
void func_ov03_02237298(void)
{
    func_ov03_0224ADEC(3, 1, 1, 8);
    func_ov03_0224ADEC(3, 0, 0x15, 8);
    func_ov03_02233B00(func_ov03_02237224);
}

/* 0x02237224 endScene1 */
void func_ov03_02237224(void)
{
    if (func_ov03_0224AECC(1) == 0 && func_ov03_0224AECC(0) == 0) {
        func_ov03_0224B1A0(0);
        func_ov03_0222F998();
        func_ov03_0224B9DC(1, 1);
        func_ov03_0224B9DC(0, 0x15);
        func_ov03_02233AEC(0, 1);
        func_ov03_02233B00(func_ov03_022364EC);
    }
}

/* 0x022371E4 wait */
void func_ov03_022371E4(void)
{
    data_02253AA4++;
    if (data_02253AA4 >= 120) {
        func_ov03_02233B00(func_ov03_02237298);
    }
}
