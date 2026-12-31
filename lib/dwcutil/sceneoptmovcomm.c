/* ov03_022365e0: the settings are being sent to the other console, on the Wi-Fi setup screen (sceneoptmovcomm.c of Nintendo's
 * DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib_f.h"
#include "ov03_util.h"
#include "ov03_w5lo3.h"

/* how it went */
enum { MOVE_FAILED, MOVE_SENT, MOVE_ENDED };

u8 data_02253A9C;

void func_ov03_022365E0(s32 event);
void func_ov03_02236670(void);
void func_ov03_0223671C(void);
void func_ov03_0223674C(void);
void func_ov03_02236750(void);
void func_ov03_02236754(void);
void func_ov03_0223676C(void);
void func_ov03_022367A8(void);
void func_ov03_022367E4(void);

/* 0x02236880 DWCi_SceneOptMovComm */
void func_ov03_02236880(void)
{
    func_ov03_022367E4();
    func_ov03_0222FBB4(0x1e);
    func_ov03_0222F1D8(0);
    func_ov03_02230224(1);
    func_ov03_02244D90(0xb);
    func_ov03_02233B00(func_ov03_022367A8);
}

/* 0x022367E4 initGraphics */
void func_ov03_022367E4(void)
{
    func_ov03_0222FCB8("char/yb5Multi.nsc.l", sub_02003294);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x022367A8 procInit */
void func_ov03_022367A8(void)
{
    func_ov03_0224ADEC(2, 0, 0x15, 8);
    func_ov03_0224BA38(0, 0x15);
    func_ov03_02233B00(func_ov03_0223676C);
}

/* 0x0223676C procInit1 */
void func_ov03_0223676C(void)
{
    if (func_ov03_0224AECC(0) == 0) {
        func_ov03_02234488(func_ov03_022365E0);
        func_ov03_02233B00(func_ov03_02236754);
    }
}

/* 0x02236754 procScene */
void func_ov03_02236754(void)
{
    func_ov03_02236750();
    func_ov03_0223674C();
}

/* 0x02236750 input */
void func_ov03_02236750(void)
{
}

/* 0x0223674C draw */
void func_ov03_0223674C(void)
{
}

/* 0x0223671C endScene */
void func_ov03_0223671C(void)
{
    func_ov03_0224ADEC(3, 0, 0x15, 8);
    func_ov03_02233B00(func_ov03_02236670);
}

/* 0x02236670 endScene1 */
void func_ov03_02236670(void)
{
    if (func_ov03_0224AECC(0) == 0 && func_ov03_022344A0()) {
        func_ov03_022301D8();
        func_ov03_0222F198();
        func_ov03_0224B1A0(0);
        func_ov03_0224B9DC(0, 0x15);
        func_ov03_02233AEC(0, 1);
        if (data_02253A9C == MOVE_FAILED) {
            func_ov03_02233B00(func_ov03_022377F4);
        } else if (data_02253A9C == MOVE_ENDED) {
            func_ov03_02233B00(func_ov03_022373F8);
        } else {
            func_ov03_02233B00(func_ov03_02236B28);
        }
    }
}

/* 0x022365E0 cbMov: what move.c tells; once the settings are sent they are erased here */
void func_ov03_022365E0(s32 event)
{
    if (event == OV03_MOVE_DONE) {
        func_ov03_0224434C();
        data_02253A9C = MOVE_SENT;
        func_ov03_02244D2C();
        func_ov03_02244D90(0x10);
    } else if (event == OV03_MOVE_ENDED) {
        data_02253A9C = MOVE_ENDED;
        func_ov03_02244D2C();
        func_ov03_02244D90(0x12);
    } else {
        data_02253A9C = MOVE_FAILED;
        func_ov03_02244D2C();
        func_ov03_02244D90(0x12);
    }
    func_ov03_02234488(0);
    func_ov03_022344F8();
    func_ov03_02233B00(func_ov03_0223671C);
}
