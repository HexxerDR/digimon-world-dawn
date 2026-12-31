/* ov03_02237cb8: waits for the other console that gets the settings, on the Wi-Fi setup screen (sceneoptmovwait.c of Nintendo's
 * DWC utility). Our own C, but for one function:
 * Public code: pokebw2, lib/dwcutilui/src/sceneoptmovwait.c for 0x02237D14, with our names.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib_f.h"
#include "ov03_util.h"
#include "ov03_w5lo3.h"

/* how the wait ended */
enum { WAIT_CANCELLED, WAIT_ENTERED, WAIT_FAILED };

u8 data_02253AB8;

void func_ov03_02237CB8(s32 event);
void func_ov03_02237D14(void);
void func_ov03_02237E38(void);
void func_ov03_02237EC8(void);
void func_ov03_02237F08(void);
void func_ov03_02237F40(void);
void func_ov03_02237F44(void);
void func_ov03_02237F8C(void);
void func_ov03_02237FA8(void);
void func_ov03_02237FD8(void);
void func_ov03_02238010(void);
void func_ov03_0223804C(void);

/* 0x0223813C DWCi_IsFold: the console is closed */
BOOL func_ov03_0223813C(void)
{
    if (Ov03DetectFold()) {
        return TRUE;
    }
    return FALSE;
}

/* 0x022380E8 DWCi_SceneOptMovWait */
void func_ov03_022380E8(void)
{
    func_ov03_02234518(func_ov03_02237CB8);
    data_02253AB8 = WAIT_CANCELLED;
    func_ov03_0223804C();
    func_ov03_0222FBB4(0x1c);
    func_ov03_0222F1D8(0);
    func_ov03_02244D90(0xb);
    func_ov03_02233B00(func_ov03_02238010);
}

/* 0x0223804C initGraphics */
void func_ov03_0223804C(void)
{
    func_ov03_0222FCB8("char/yb5Multi.nsc.l", sub_02003294);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x02238010 procInit */
void func_ov03_02238010(void)
{
    func_ov03_0224ADEC(2, 0, 0x15, 8);
    func_ov03_0224BA38(0, 0x15);
    func_ov03_02233B00(func_ov03_02237FD8);
}

/* 0x02237FD8 procInit1 */
void func_ov03_02237FD8(void)
{
    if (func_ov03_0224AECC(0) == 0) {
        func_ov03_0222FC30(1);
        func_ov03_02233B00(func_ov03_02237FA8);
    }
}

/* 0x02237FA8 procInit2: waits for the button at the bottom */
void func_ov03_02237FA8(void)
{
    if (func_ov03_0222F858() != -2) {
        func_ov03_02233B00(func_ov03_02237F8C);
    }
}

/* 0x02237F8C procScene */
void func_ov03_02237F8C(void)
{
    func_ov03_02237F44();
    func_ov03_02237F40();
    func_ov03_02237F08();
}

/* 0x02237F44 input: closing the console counts as the button */
void func_ov03_02237F44(void)
{
    if (func_ov03_0224BF18(2)) {
        func_ov03_0222F838(0);
    } else if (func_ov03_0223813C()) {
        func_ov03_0222F838(0);
    }
}

/* 0x02237F40 draw */
void func_ov03_02237F40(void)
{
}

/* 0x02237F08 button */
void func_ov03_02237F08(void)
{
    if (func_ov03_0222F858() == 0) {
        func_ov03_02244D2C();
        func_ov03_02244D90(7);
        func_ov03_02233B00(func_ov03_02237EC8);
    }
}

/* 0x02237EC8 endScene */
void func_ov03_02237EC8(void)
{
    if (data_02253AB8 == WAIT_CANCELLED) {
        func_ov03_022344F8();
    }
    func_ov03_0222F7C8();
    func_ov03_0224AC50(8);
    func_ov03_02233B00(func_ov03_02237E38);
}

/* 0x02237E38 endScene1 */
void func_ov03_02237E38(void)
{
    if (func_ov03_0224AECC(1) != 0) {
        return;
    }
    if (data_02253AB8 == WAIT_CANCELLED && !func_ov03_022344A0()) {
        return;
    }
    func_ov03_0222F86C();
    if (data_02253AB8 == WAIT_CANCELLED) {
        func_ov03_0224ADEC(3, 1, 1, 8);
    }
    func_ov03_0224ADEC(3, 0, 0x15, 8);
    func_ov03_02233B00(func_ov03_02237D14);
}

/* 0x02237D14 endScene2 (public code) */
void func_ov03_02237D14(void)
{
    if (func_ov03_0224AECC(0) != 0) {
        return;
    }
    if (data_02253AB8 == WAIT_CANCELLED && func_ov03_0224AECC(1) != 0) {
        return;
    }
    if (!func_ov03_0222F7F8()) {
        return;
    }
    if (data_02253AB8 == WAIT_CANCELLED && !func_ov03_022344A0()) {
        return;
    }
    func_ov03_0222F198();
    func_ov03_0224B1A0(0);
    if (data_02253AB8 == WAIT_CANCELLED) {
        func_ov03_0222F998();
        func_ov03_0224B9DC(1, 1);
    }
    func_ov03_0224B9DC(0, 0x15);
    if (data_02253AB8 == WAIT_CANCELLED) {
        func_ov03_02233AEC(0, 1);
        func_ov03_02233B00(func_ov03_022364EC);
    } else if (data_02253AB8 == WAIT_FAILED) {
        func_ov03_02233AEC(0, 1);
        func_ov03_02233B00(func_ov03_022377F4);
    } else {
        func_ov03_02233AEC(0, 1);
        func_ov03_02233B00(func_ov03_02237BE8);
    }
}

/* 0x02237CB8 cbMov: what move.c tells */
void func_ov03_02237CB8(s32 event)
{
    func_ov03_02244D2C();
    if (event == OV03_MOVE_ENTERED) {
        data_02253AB8 = WAIT_ENTERED;
        func_ov03_02244D90(0x10);
    } else {
        data_02253AB8 = WAIT_FAILED;
        func_ov03_02244D90(0x12);
    }
    func_ov03_02234488(0);
    func_ov03_02233B00(func_ov03_02237EC8);
}
