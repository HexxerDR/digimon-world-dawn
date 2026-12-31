/* ov03_02241b38: the connection test of the Wi-Fi setup screen (scenesettest.c of Nintendo's DWC utility), with the library's
 * automatic connection. Our own C, but for two functions:
 * Public code: pokebw2, lib/dwcutilui/src/scenesettest.c for 0x02241B38 and 0x02241B48, with our names; 0x02241B48 calls
 * DWCi_HEAPlAlloc 0224BB48, the newer version DWCi_HEAPlAllocEx.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_f.h"
#include "ov03_util.h"
#include "ov03_w5lo4.h"

void func_ov03_02241B38(u32 name, void *p, s32 size); /* acFree */
void *func_ov03_02241B48(u32 name, s32 size); /* acAlloc */

/* the utility's heap, DMA channel 3, wireless switched on and off by the library; the mode is set at run time */
const Ov03AcConfig data_02250094 = { func_ov03_02241B48, func_ov03_02241B38, 3, 1, 0, 0 };

u8 data_02253B28; /* the test succeeded */

void func_ov03_02241B5C(Ov03Task *task, void *arg);
void func_ov03_02241BD4(void);
void func_ov03_02241C70(void);
void func_ov03_02241CA0(void);
void func_ov03_02241CD0(void);
void func_ov03_02241CD4(void);
void func_ov03_02241CD8(void);
void func_ov03_02241CDC(void);
void func_ov03_02241CF8(void);
void func_ov03_02241D3C(void);
void func_ov03_02241DB0(void);
void func_ov03_02241E48(void);

/* 0x02241F0C DWCi_SceneSetTest */
void func_ov03_02241F0C(void)
{
    s32 from;

    data_02253B28 = FALSE;
    func_ov03_02241E48();
    func_ov03_02233A88(0, &from);
    if (from == 0) {
        func_ov03_0222F9DC(0x31, -1, 0);
    }
    func_ov03_0222FC68(2);
    if (from == 0) {
        func_ov03_0222FFF0();
    }
    func_ov03_0222FBB4(0x2c);
    func_ov03_0222F1D8(0);
    func_ov03_02241DB0();
    func_ov03_02230224(0);
    func_ov03_02244D90(0xc);
    func_ov03_02233B00(func_ov03_02241D3C);
}

/* 0x02241E48 initGraphics */
void func_ov03_02241E48(void)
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

/* 0x02241DB0 initAc: tests the connection being edited, or the USB connector (from 2) */
void func_ov03_02241DB0(void)
{
    Ov03SettingsEdit *edit = func_ov03_02244CA8();
    Ov03AcConfig config;
    s32 from;

    sub_0200748c(&data_02250094, &config, sizeof(config));
    func_ov03_02233A88(0, &from);
    if (from == 2) {
        config.mode = 4;
    } else {
        config.mode = edit->index + 1;
    }
    if (!sub_02093fe8(&config)) {
        sub_02006fdc();
    }
    if (from == 0) {
        sub_02093dbc(edit->index, edit);
    }
    func_ov03_0224CD08(0, func_ov03_02241B5C, 0, 0x78);
}

/* 0x02241D3C procInit */
void func_ov03_02241D3C(void)
{
    s32 from;

    func_ov03_0224ADEC(2, 0, 0x15, 8);
    func_ov03_0224BA38(0, 0x15);
    func_ov03_02233A88(0, &from);
    if (from == 0) {
        func_ov03_0224ADEC(2, 1, 1, 8);
        func_ov03_0224BA38(1, 1);
    }
    func_ov03_02233B00(func_ov03_02241CF8);
}

/* 0x02241CF8 procInit1 */
void func_ov03_02241CF8(void)
{
    if (func_ov03_0224AECC(1) == 0 && func_ov03_0224AECC(0) == 0) {
        func_ov03_02233B00(func_ov03_02241CDC);
    }
}

/* 0x02241CDC procScene */
void func_ov03_02241CDC(void)
{
    func_ov03_02241CD8();
    func_ov03_02241CD4();
    func_ov03_02241CD0();
}

/* 0x02241CD8 input */
void func_ov03_02241CD8(void)
{
}

/* 0x02241CD4 draw */
void func_ov03_02241CD4(void)
{
}

/* 0x02241CD0 button */
void func_ov03_02241CD0(void)
{
}

/* 0x02241CA0 endScene */
void func_ov03_02241CA0(void)
{
    func_ov03_0224ADEC(3, 0, 0x15, 8);
    func_ov03_02233B00(func_ov03_02241C70);
}

/* 0x02241C70 endScene1 */
void func_ov03_02241C70(void)
{
    if (func_ov03_0224AECC(0) == 0) {
        func_ov03_02233B00(func_ov03_02241BD4);
    }
}

/* 0x02241BD4 endScene2: puts the Wi-Fi ID back into the first two pages, then the message of the success or the error */
void func_ov03_02241BD4(void)
{
    Ov03SettingsPage *pages = func_ov03_02244440();

    if (!sub_02093df0()) {
        return;
    }
    sub_020075bc(sub_020a8dcc(), pages[0].wifi, sizeof(pages[0].wifi));
    sub_020075bc(sub_020a8dcc(), pages[1].wifi, sizeof(pages[1].wifi));
    func_ov03_0222F198();
    func_ov03_0224B1A0(0);
    func_ov03_0224B9DC(0, 0x15);
    if (!data_02253B28) {
        func_ov03_02233AEC(0, 1);
        func_ov03_02233B00(func_ov03_0223C314);
    } else {
        func_ov03_02233AEC(0, 1);
        func_ov03_02233B00(func_ov03_02242248);
    }
}

/* 0x02241B5C taskAc: runs the connection until it stands or fails */
void func_ov03_02241B5C(Ov03Task *task, void *arg)
{
    s32 result = sub_02093f08();

    if (result == 0) {
        return;
    }
    func_ov03_022301D8();
    func_ov03_02244D2C();
    if (result > 0) {
        data_02253B28 = TRUE;
        func_ov03_02244D90(0x11);
    } else {
        func_ov03_0223BC00(sub_02093e70());
        func_ov03_02244D90(0x12);
    }
    func_ov03_02233B00(func_ov03_02241CA0);
    func_ov03_0224CC54(0, task);
}

/* 0x02241B48 acAlloc (public code) */
void *func_ov03_02241B48(u32 name, s32 size)
{
    return func_ov03_0224BB48(size, 0x20);
}

/* 0x02241B38 acFree (public code) */
void func_ov03_02241B38(u32 name, void *p, s32 size)
{
    func_ov03_0224BA8C(p);
}
