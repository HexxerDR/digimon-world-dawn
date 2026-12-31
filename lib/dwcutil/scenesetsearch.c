/* ov03_0223fec0: the scan for access points on the Wi-Fi setup screen (scenesetsearch.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib_f.h"
#include "ov03_util.h"
#include "ov03_w5lo4.h"

/* how the scan ended */
enum { SEARCH_CANCELLED, SEARCH_FOUND, SEARCH_NONE, SEARCH_ONLY_WPA /* none that the utility can set */ };

u16 data_02253B0C; /* the frames so far */
u8 data_02253B08; /* how the scan ended */

void func_ov03_0223FEC0(void);
void func_ov03_0223FEEC(void);
void func_ov03_0223FF24(void);
void func_ov03_02240008(void);
void func_ov03_02240064(void);
void func_ov03_0224008C(void);
void func_ov03_022400C4(void);
void func_ov03_022400C8(void);
void func_ov03_022400F8(void);
void func_ov03_02240224(void);
void func_ov03_02240244(void);
void func_ov03_02240278(void);
void func_ov03_022402C4(void);
void func_ov03_02240320(void);

/* 0x022403E4 DWCi_SceneSetSearch */
void func_ov03_022403E4(void)
{
    data_02253B0C = 0;
    data_02253B08 = SEARCH_CANCELLED;
    func_ov03_02240320();
    func_ov03_0222F9DC(0x33, -1, 0);
    func_ov03_0222FFF0();
    func_ov03_0222FC68(2);
    func_ov03_0222FBB4(0x33);
    func_ov03_0222F1D8(0);
    func_ov03_022440F0();
    func_ov03_02243FD0();
    func_ov03_02244D90(0xa);
    func_ov03_02233B00(func_ov03_022402C4);
}

/* 0x02240320 initGraphics */
void func_ov03_02240320(void)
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

/* 0x022402C4 procInit */
void func_ov03_022402C4(void)
{
    func_ov03_0224ADEC(2, 1, 1, 8);
    func_ov03_0224ADEC(2, 0, 0x15, 8);
    func_ov03_0224BA38(1, 1);
    func_ov03_0224BA38(0, 0x15);
    func_ov03_02233B00(func_ov03_02240278);
}

/* 0x02240278 procInit1 */
void func_ov03_02240278(void)
{
    if (func_ov03_0224AECC(1) == 0 && func_ov03_0224AECC(0) == 0) {
        func_ov03_0222FC30(1);
        func_ov03_02233B00(func_ov03_02240244);
    }
}

/* 0x02240244 procInit2: waits for the button at the bottom */
void func_ov03_02240244(void)
{
    if (func_ov03_0222F858() != -2) {
        func_ov03_0222F7E0();
        func_ov03_02233B00(func_ov03_02240224);
    }
}

/* 0x02240224 procScene */
void func_ov03_02240224(void)
{
    func_ov03_022400C8();
    func_ov03_022400C4();
    func_ov03_0224008C();
    func_ov03_022400F8();
}

/* 0x022400F8 checkScan: after 300 frames, looks at what the scan found */
void func_ov03_022400F8(void)
{
    Ov03ApEntry *entries;
    s32 count;
    s32 i;

    data_02253B0C++;
    if (data_02253B0C < 300) {
        return;
    }
    func_ov03_02244D2C();
    count = func_ov03_02243E80(&entries);
    if (count == 0) {
        data_02253B08 = SEARCH_NONE;
        func_ov03_02246A40(0xf, 1, 1, -1, 0);
        func_ov03_02244D90(0x12);
        func_ov03_0222F7C8();
        func_ov03_02233B00(func_ov03_0223FEEC);
        return;
    }
    for (i = 0; i < count; i++) {
        if (entries[i].security != OV03_AP_WPA) {
            break;
        }
    }
    if (i == count) {
        data_02253B08 = SEARCH_ONLY_WPA;
        func_ov03_02246A40(0xe, 1, 1, -1, 0);
        func_ov03_02244D90(0x12);
        func_ov03_0222F7C8();
        func_ov03_02233B00(func_ov03_0223FEEC);
        return;
    }
    data_02253B08 = SEARCH_FOUND;
    func_ov03_02244D90(0xf);
    func_ov03_02233B00(func_ov03_02240064);
}

/* 0x022400C8 input */
void func_ov03_022400C8(void)
{
    if (func_ov03_0224BF18(2)) {
        func_ov03_02244D2C();
        func_ov03_0222F838(0);
    }
}

/* 0x022400C4 draw */
void func_ov03_022400C4(void)
{
}

/* 0x0224008C button: ends the scan */
void func_ov03_0224008C(void)
{
    if (func_ov03_0222F858() == 0) {
        func_ov03_02244D2C();
        func_ov03_02244D90(7);
        func_ov03_02233B00(func_ov03_02240064);
    }
}

/* 0x02240064 endScene */
void func_ov03_02240064(void)
{
    func_ov03_0222F7C8();
    func_ov03_0224AC50(8);
    func_ov03_02233B00(func_ov03_02240008);
}

/* 0x02240008 endScene1 */
void func_ov03_02240008(void)
{
    if (func_ov03_0224AECC(1) == 0) {
        func_ov03_0222F86C();
        func_ov03_0224ADEC(3, 1, 1, 8);
        func_ov03_0224ADEC(3, 0, 0x15, 8);
        func_ov03_02233B00(func_ov03_0223FF24);
    }
}

/* 0x0223FF24 endScene2 */
void func_ov03_0223FF24(void)
{
    if (func_ov03_0224AECC(1) == 0 && func_ov03_0224AECC(0) == 0 && func_ov03_0222F7F8()) {
        while (!func_ov03_02243EE0()) {
        }
        func_ov03_0222F198();
        func_ov03_0224B1A0(0);
        func_ov03_0222F998();
        func_ov03_0224B9DC(1, 1);
        func_ov03_0224B9DC(0, 0x15);
        if (data_02253B08 != SEARCH_FOUND) {
            func_ov03_022440B4();
            func_ov03_02244768(func_ov03_02244CA8()->index);
            func_ov03_02233AEC(2, 1);
            func_ov03_02233B00(func_ov03_02241A08);
        } else {
            func_ov03_02233AEC(0, 1);
            func_ov03_02233AB0(0, 0);
            func_ov03_02233B00(func_ov03_0223A11C);
        }
    }
}

/* 0x0223FEEC procError */
void func_ov03_0223FEEC(void)
{
    if (func_ov03_022469E0() == 0) {
        func_ov03_02244D90(6);
        func_ov03_022469F4();
        func_ov03_02233B00(func_ov03_0223FEC0);
    }
}

/* 0x0223FEC0 procError1 */
void func_ov03_0223FEC0(void)
{
    if (!func_ov03_022469C4()) {
        func_ov03_02233B00(func_ov03_02240064);
    }
}
