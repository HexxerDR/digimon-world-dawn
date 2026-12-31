/* ov03_0223815c: the AOSS setup of the Wi-Fi setup screen: waits for the access point's button (scenesetaossbutton.c of Nintendo's
 * DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib_f.h"
#include "ov03_util.h"
#include "ov03_w5lo3.h"

Ov03Task *data_02253AC4; /* the VBlank task that reads the buttons while the setup runs */
u16 data_02253AC0; /* the frames since the setup succeeded */
u8 data_02253ABC; /* the setup succeeded */

void func_ov03_0223815C(void);
void func_ov03_02238194(void);
void func_ov03_022381EC(void);
void func_ov03_02238218(void);
void func_ov03_02238250(Ov03Task *task, void *arg);
void func_ov03_02238274(void);
void func_ov03_02238368(void);
void func_ov03_022383D8(void);
void func_ov03_0223841C(void);
void func_ov03_02238478(void);
void func_ov03_0223847C(void);
void func_ov03_022384C4(void);
void func_ov03_022385BC(void);
void func_ov03_02238610(void);
void func_ov03_0223865C(void);
void func_ov03_022386B8(void);

/* 0x022387E4 DWCi_IsFold: the console is closed */
BOOL func_ov03_022387E4(void)
{
    if (Ov03DetectFold()) {
        return TRUE;
    }
    return FALSE;
}

/* 0x0223877C DWCi_SceneSetAossButton */
void func_ov03_0223877C(void)
{
    data_02253AC0 = 0;
    func_ov03_022386B8();
    func_ov03_0222FFF0();
    func_ov03_0222F9DC(0x36, -1, 0);
    func_ov03_0222FC68(2);
    func_ov03_0222FBB4(0x22);
    func_ov03_0222F1D8(0);
    func_ov03_0223391C();
    func_ov03_02244D90(0xb);
    func_ov03_02233B00(func_ov03_0223865C);
}

/* 0x022386B8 initGraphics */
void func_ov03_022386B8(void)
{
    func_ov03_0222FCB8("char/jbBgStep3.ncg.l", sub_02002f54);
    func_ov03_0222FCB8("char/ybBgStep3.ncl.l", sub_02003758);
    func_ov03_0222FCB8("char/xb4Multi.nsc.l", sub_02003294);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x0223865C procInit */
void func_ov03_0223865C(void)
{
    func_ov03_0224ADEC(2, 1, 1, 8);
    func_ov03_0224ADEC(2, 0, 0x15, 8);
    func_ov03_0224BA38(1, 1);
    func_ov03_0224BA38(0, 0x15);
    func_ov03_02233B00(func_ov03_02238610);
}

/* 0x02238610 procInit1 */
void func_ov03_02238610(void)
{
    if (func_ov03_0224AECC(1) == 0 && func_ov03_0224AECC(0) == 0) {
        func_ov03_0222FC30(1);
        func_ov03_02233B00(func_ov03_022385BC);
    }
}

/* 0x022385BC procInit2: waits for the button at the bottom */
void func_ov03_022385BC(void)
{
    if (func_ov03_0222F858() != -2) {
        data_02253AC4 = func_ov03_0224CD08(1, func_ov03_02238250, 0, 0x78);
        func_ov03_02233B00(func_ov03_022384C4);
    }
}

/* 0x022384C4 procScene: runs the setup */
void func_ov03_022384C4(void)
{
    func_ov03_0223847C();
    func_ov03_02238478();
    func_ov03_0223841C();
    switch (func_ov03_02233850()) {
    case 0:
        break;
    case 1:
        if (data_02253AC4 != 0) {
            data_02253ABC = TRUE;
            func_ov03_0224CC48(1, data_02253AC4);
            data_02253AC4 = 0;
            func_ov03_02233B00(func_ov03_02238194);
        }
        break;
    case 2:
        if (data_02253AC4 != 0) {
            func_ov03_02244D2C();
            func_ov03_02246A40(0xc, 1, 1, -1, 0);
            func_ov03_02244D90(9);
            func_ov03_0222F7C8();
            func_ov03_0224CC48(1, data_02253AC4);
            data_02253AC4 = 0;
            func_ov03_02233B00(func_ov03_02238218);
        }
        break;
    }
}

/* 0x0223847C input: closing the console counts as the button */
void func_ov03_0223847C(void)
{
    if (func_ov03_0224BF18(2)) {
        func_ov03_0222F838(0);
    } else if (func_ov03_022387E4()) {
        func_ov03_0222F838(0);
    }
}

/* 0x02238478 draw */
void func_ov03_02238478(void)
{
}

/* 0x0223841C button: cancels the setup */
void func_ov03_0223841C(void)
{
    if (func_ov03_0222F858() == 0 && data_02253AC4 != 0) {
        func_ov03_0224CC54(1, data_02253AC4);
        data_02253AC4 = 0;
        func_ov03_0222F7C8();
        func_ov03_02233B00(func_ov03_0223815C);
    }
}

/* 0x022383D8 endScene */
void func_ov03_022383D8(void)
{
    func_ov03_0222F7C8();
    if (data_02253AC4 != 0) {
        func_ov03_0224CC48(1, data_02253AC4);
    }
    func_ov03_0224AC50(8);
    func_ov03_02233B00(func_ov03_02238368);
}

/* 0x02238368 endScene1 */
void func_ov03_02238368(void)
{
    if (func_ov03_0224AECC(1) == 0) {
        func_ov03_0222F86C();
        if (!data_02253ABC) {
            func_ov03_0224ADEC(3, 1, 1, 8);
        }
        func_ov03_0224ADEC(3, 0, 0x15, 8);
        func_ov03_02233B00(func_ov03_02238274);
    }
}

/* 0x02238274 endScene2 */
void func_ov03_02238274(void)
{
    if (func_ov03_0224AECC(0) != 0) {
        return;
    }
    if (!data_02253ABC && func_ov03_0224AECC(1) != 0) {
        return;
    }
    if (!func_ov03_0222F7F8()) {
        return;
    }
    func_ov03_022338C0(data_02253ABC != FALSE);
    func_ov03_0222F198();
    func_ov03_0224B1A0(0);
    if (!data_02253ABC) {
        func_ov03_0222F998();
        func_ov03_0224B9DC(1, 1);
    }
    func_ov03_0224B9DC(0, 0x15);
    if (!data_02253ABC) {
        func_ov03_02233AEC(2, 1);
        func_ov03_02233B00(func_ov03_02241A08);
    } else {
        func_ov03_02233AEC(0, 0);
        func_ov03_02233B00(func_ov03_02238A14);
    }
}

/* 0x02238250 taskVBlank: reads the buttons, as the setup does not return for a while */
void func_ov03_02238250(Ov03Task *task, void *arg)
{
    func_ov03_0224C1EC();
    func_ov03_0224CD24(0);
    func_ov03_0223847C();
    func_ov03_0223841C();
}

/* 0x02238218 procError */
void func_ov03_02238218(void)
{
    if (func_ov03_022469E0() == 0) {
        func_ov03_02244D90(6);
        func_ov03_022469F4();
        func_ov03_02233B00(func_ov03_022381EC);
    }
}

/* 0x022381EC procError1 */
void func_ov03_022381EC(void)
{
    if (!func_ov03_022469C4()) {
        func_ov03_02233B00(func_ov03_022383D8);
    }
}

/* 0x02238194 procWait: the message of the success stays for 1080 frames */
void func_ov03_02238194(void)
{
    func_ov03_0223847C();
    func_ov03_02238478();
    func_ov03_0223841C();
    data_02253AC0++;
    if (data_02253AC0 >= 1080) {
        func_ov03_02244D2C();
        func_ov03_02233B00(func_ov03_022383D8);
    }
}

/* 0x0223815C procCancel */
void func_ov03_0223815C(void)
{
    func_ov03_02244D2C();
    func_ov03_02244D90(7);
    data_02253ABC = FALSE;
    func_ov03_02233B00(func_ov03_022383D8);
}
