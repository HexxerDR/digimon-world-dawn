/* ov03_02236e00: "move the settings to another console?" of the Wi-Fi setup screen (sceneoptmovconfirm1.c of Nintendo's DWC
 * utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib_f.h"
#include "ov03_util.h"
#include "ov03_w5lo3.h"

u8 data_02253AA0; /* the player has said yes */

void func_ov03_02236E00(void);
void func_ov03_02236ED8(void);
void func_ov03_02236F48(void);
void func_ov03_02236F70(void);
void func_ov03_02236FCC(void);
void func_ov03_02236FD0(void);
void func_ov03_02237014(void);
void func_ov03_02237030(void);
void func_ov03_02237064(void);
void func_ov03_0223709C(void);
void func_ov03_022370F8(void);

/* 0x02237194 DWCi_SceneOptMovConfirm1 */
void func_ov03_02237194(void)
{
    data_02253AA0 = FALSE;
    func_ov03_022370F8();
    func_ov03_02230010(0x13);
    func_ov03_0222F9DC(0x3c, -1, 0);
    func_ov03_0222FBB4(0x1b);
    func_ov03_02233B00(func_ov03_0223709C);
}

/* 0x022370F8 initGraphics */
void func_ov03_022370F8(void)
{
    func_ov03_0222FCB8("char/yb5Multi.nsc.l", sub_02003294);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x0223709C procInit */
void func_ov03_0223709C(void)
{
    func_ov03_0224ADEC(2, 1, 1, 8);
    func_ov03_0224ADEC(2, 0, 0x15, 8);
    func_ov03_0224BA38(1, 1);
    func_ov03_0224BA38(0, 0x15);
    func_ov03_02233B00(func_ov03_02237064);
}

/* 0x02237064 procInit1 */
void func_ov03_02237064(void)
{
    if (func_ov03_0224AECC(0) == 0) {
        func_ov03_0222FC30(3);
        func_ov03_02233B00(func_ov03_02237030);
    }
}

/* 0x02237030 procInit2: waits for the buttons at the bottom */
void func_ov03_02237030(void)
{
    if (func_ov03_0222F858() != -2) {
        func_ov03_0222F7E0();
        func_ov03_02233B00(func_ov03_02237014);
    }
}

/* 0x02237014 procScene */
void func_ov03_02237014(void)
{
    func_ov03_02236FD0();
    func_ov03_02236FCC();
    func_ov03_02236F70();
}

/* 0x02236FD0 input */
void func_ov03_02236FD0(void)
{
    if (func_ov03_0224BF18(1)) {
        func_ov03_0222F838(1);
    }
    if (func_ov03_0224BF18(2)) {
        func_ov03_0222F838(0);
    }
}

/* 0x02236FCC draw */
void func_ov03_02236FCC(void)
{
}

/* 0x02236F70 button: 0 = no, 1 = yes */
void func_ov03_02236F70(void)
{
    switch (func_ov03_0222F858()) {
    case 0:
        func_ov03_02244D90(7);
        break;
    case 1:
        func_ov03_02244D90(6);
        data_02253AA0 = TRUE;
        break;
    default:
        return;
    }
    func_ov03_02233B00(func_ov03_02236F48);
}

/* 0x02236F48 endScene */
void func_ov03_02236F48(void)
{
    func_ov03_0222F7C8();
    func_ov03_0224AC50(8);
    func_ov03_02233B00(func_ov03_02236ED8);
}

/* 0x02236ED8 endScene1 */
void func_ov03_02236ED8(void)
{
    if (func_ov03_0224AECC(1) == 0) {
        func_ov03_0222F86C();
        if (!data_02253AA0) {
            func_ov03_0224ADEC(3, 1, 1, 8);
        }
        func_ov03_0224ADEC(3, 0, 0x15, 8);
        func_ov03_02233B00(func_ov03_02236E00);
    }
}

/* 0x02236E00 endScene2 */
void func_ov03_02236E00(void)
{
    if (func_ov03_0224AECC(0) == 0 && (data_02253AA0 || func_ov03_0224AECC(1) == 0) && func_ov03_0222F7F8()) {
        func_ov03_0224B1A0(0);
        if (!data_02253AA0) {
            func_ov03_0222F998();
            func_ov03_0224B9DC(1, 1);
        }
        func_ov03_0224B9DC(0, 0x15);
        if (!data_02253AA0) {
            func_ov03_02233AEC(0, 1);
            func_ov03_02233B00(func_ov03_022364EC);
        } else {
            func_ov03_02233AEC(0, 1);
            func_ov03_02233B00(func_ov03_02236DD8);
        }
    }
}
