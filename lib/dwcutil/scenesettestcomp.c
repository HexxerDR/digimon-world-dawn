/* ov03_02241fa0: "the connection test succeeded" of the Wi-Fi setup screen (scenesettestcomp.c of Nintendo's DWC utility); the message
 * stays for 180 frames. Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib_f.h"
#include "ov03_util.h"
#include "ov03_w5lo4.h"

u8 data_02253B2C; /* the frames so far */

void func_ov03_02241FA0(void);
void func_ov03_02242020(void);
void func_ov03_022420DC(void);
void func_ov03_0224213C(void);
void func_ov03_02242140(void);
void func_ov03_02242158(void);
void func_ov03_02242188(void);
void func_ov03_022421C4(void);

/* 0x02242248 DWCi_SceneSetTestCompletet */
void func_ov03_02242248(void)
{
    data_02253B2C = 0;
    func_ov03_022421C4();
    func_ov03_0222FBB4(0x2d);
    func_ov03_02233B00(func_ov03_02242188);
}

/* 0x022421C4 initGraphics */
void func_ov03_022421C4(void)
{
    func_ov03_0222FCB8("char/xb4Multi.nsc.l", sub_02003294);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x02242188 procInit */
void func_ov03_02242188(void)
{
    func_ov03_0224ADEC(2, 0, 0x15, 8);
    func_ov03_0224BA38(0, 0x15);
    func_ov03_02233B00(func_ov03_02242158);
}

/* 0x02242158 procInit1 */
void func_ov03_02242158(void)
{
    if (func_ov03_0224AECC(0) == 0) {
        func_ov03_02233B00(func_ov03_02242140);
    }
}

/* 0x02242140 procScene */
void func_ov03_02242140(void)
{
    func_ov03_02241FA0();
    func_ov03_0224213C();
}

/* 0x0224213C draw */
void func_ov03_0224213C(void)
{
}

/* 0x022420DC endScene */
void func_ov03_022420DC(void)
{
    s32 from;

    func_ov03_02233A88(0, &from);
    if (from != 0) {
        func_ov03_0224544C();
    }
    func_ov03_0224ADEC(3, 1, 1, 8);
    func_ov03_0224ADEC(3, 0, 0x15, 8);
    func_ov03_02233B00(func_ov03_02242020);
}

/* 0x02242020 endScene1: back to the settings of the connection, or to the menu */
void func_ov03_02242020(void)
{
    s32 from;

    if (func_ov03_0224AECC(1) != 0 || func_ov03_0224AECC(0) != 0) {
        return;
    }
    if (!func_ov03_02244F18()) {
        return;
    }
    func_ov03_0224B1A0(0);
    func_ov03_0222F998();
    func_ov03_0224B9DC(1, 1);
    func_ov03_0224B9DC(0, 0x15);
    func_ov03_02233AEC(2, 1);
    func_ov03_02233A88(0, &from);
    if (from == 0) {
        func_ov03_02233AB0(0, 0);
        func_ov03_02233B00(func_ov03_0223E890);
    } else {
        func_ov03_02233B00(func_ov03_022350F8);
    }
}

/* 0x02241FA0 wait: a utility that was started with the settings (entry 1) ends here, unless the test came from their list (from 0) */
void func_ov03_02241FA0(void)
{
    s32 from;

    data_02253B2C++;
    if (data_02253B2C >= 180) {
        func_ov03_02233A88(0, &from);
        switch (func_ov03_02233A60()) {
        case 0:
            break;
        case 1:
            if (from != 0) {
                func_ov03_02233B00(func_ov03_02234840);
                return;
            }
            break;
        }
        func_ov03_02233B00(func_ov03_022420DC);
    }
}
