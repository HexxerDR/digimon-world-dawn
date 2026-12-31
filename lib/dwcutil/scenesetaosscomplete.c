/* ov03_02238804: "the AOSS setup is done" of the Wi-Fi setup screen (scenesetaosscomplete.c of Nintendo's DWC utility); the message
 * stays for 120 frames. Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib_f.h"
#include "ov03_util.h"
#include "ov03_w5lo3.h"

u8 data_02253AC8; /* the frames so far */

void func_ov03_02238804(void);
void func_ov03_02238844(void);
void func_ov03_022388C4(void);
void func_ov03_02238908(void);
void func_ov03_0223890C(void);
void func_ov03_02238924(void);
void func_ov03_02238954(void);
void func_ov03_02238990(void);

/* 0x02238A14 DWCi_SceneSetAossComplete */
void func_ov03_02238A14(void)
{
    data_02253AC8 = 0;
    func_ov03_02238990();
    func_ov03_0222FFF0();
    func_ov03_0222FBB4(0x23);
    func_ov03_02244D90(0x10);
    func_ov03_02233B00(func_ov03_02238954);
}

/* 0x02238990 initGraphics */
void func_ov03_02238990(void)
{
    func_ov03_0222FCB8("char/xb4Multi.nsc.l", sub_02003294);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x02238954 procInit */
void func_ov03_02238954(void)
{
    func_ov03_0224ADEC(2, 0, 0x15, 8);
    func_ov03_0224BA38(0, 0x15);
    func_ov03_02233B00(func_ov03_02238924);
}

/* 0x02238924 procInit1 */
void func_ov03_02238924(void)
{
    if (func_ov03_0224AECC(0) == 0) {
        func_ov03_02233B00(func_ov03_0223890C);
    }
}

/* 0x0223890C procScene */
void func_ov03_0223890C(void)
{
    func_ov03_02238804();
    func_ov03_02238908();
}

/* 0x02238908 draw */
void func_ov03_02238908(void)
{
}

/* 0x022388C4 endScene */
void func_ov03_022388C4(void)
{
    func_ov03_0224ADEC(3, 1, 1, 8);
    func_ov03_0224ADEC(3, 0, 0x15, 8);
    func_ov03_02233B00(func_ov03_02238844);
}

/* 0x02238844 endScene1 */
void func_ov03_02238844(void)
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

/* 0x02238804 wait */
void func_ov03_02238804(void)
{
    data_02253AC8++;
    if (data_02253AC8 >= 120) {
        func_ov03_02233B00(func_ov03_022388C4);
    }
}
