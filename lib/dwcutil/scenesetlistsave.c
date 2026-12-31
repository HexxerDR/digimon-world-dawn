/* ov03_0223eaa0: saves the settings of a connection on the Wi-Fi setup screen and tells it (scenesetlistsave.c of Nintendo's DWC
 * utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib_f.h"
#include "ov03_util.h"
#include "ov03_w5o15.h"

void func_ov03_0223EAA0(void);
void func_ov03_0223EB0C(void);
void func_ov03_0223EB50(void);
void func_ov03_0223EB54(void);
void func_ov03_0223EB58(void);
void func_ov03_0223EB8C(void);
void func_ov03_0223EBEC(void);
void func_ov03_0223EC48(void);

/* 0x0223ECF4 DWCi_SceneSetListSave */
void func_ov03_0223ECF4(void)
{
    func_ov03_0223EC48();
    func_ov03_0222FFF0();
    func_ov03_02244680();
    func_ov03_02233B00(func_ov03_0223EBEC);
}

/* 0x0223EC48 initGraphics */
void func_ov03_0223EC48(void)
{
    func_ov03_0222FCB8("char/jbBgStep3.ncg.l", sub_02002f54);
    func_ov03_0222FCB8("char/ybBgStep3.ncl.l", sub_02003758);
    func_ov03_0222FCB8("char/xb4None.nsc.l", sub_02003294);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x0223EBEC procInit */
void func_ov03_0223EBEC(void)
{
    func_ov03_0224ADEC(2, 1, 1, 8);
    func_ov03_0224ADEC(2, 0, 0x14, 8);
    func_ov03_0224BA38(1, 1);
    func_ov03_0224BA38(0, 0x14);
    func_ov03_02233B00(func_ov03_0223EB8C);
}

/* 0x0223EB8C procInit1: the message, for a while */
void func_ov03_0223EB8C(void)
{
    if (func_ov03_0224AECC(1) == 0 && func_ov03_0224AECC(0) == 0) {
        func_ov03_02246A40(0x44, 5, 1, -1, 0);
        func_ov03_02233B00(func_ov03_0223EB58);
    }
}

/* 0x0223EB58 procScene: waits until the message is gone */
void func_ov03_0223EB58(void)
{
    func_ov03_0223EB54();
    func_ov03_0223EB50();
    if (!func_ov03_022469C4()) {
        func_ov03_02233B00(func_ov03_0223EB0C);
    }
}

/* 0x0223EB54 input */
void func_ov03_0223EB54(void)
{
}

/* 0x0223EB50 draw */
void func_ov03_0223EB50(void)
{
}

/* 0x0223EB0C endScene */
void func_ov03_0223EB0C(void)
{
    func_ov03_0224ADEC(3, 1, 1, 8);
    func_ov03_0224ADEC(3, 0, 0x14, 8);
    func_ov03_02233B00(func_ov03_0223EAA0);
}

/* 0x0223EAA0 endScene1: back to the choice of the connection */
void func_ov03_0223EAA0(void)
{
    if (func_ov03_0224AECC(1) == 0 && func_ov03_0224AECC(0) == 0) {
        func_ov03_0222F998();
        func_ov03_0224B9DC(1, 1);
        func_ov03_0224B9DC(0, 0x14);
        func_ov03_02233AEC(2, 1);
        func_ov03_02233B00(func_ov03_02241258);
    }
}
