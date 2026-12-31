#include "types.h"
#include "arm9_big_arm9a.h"
#include "nitro_hwreg.h"

typedef struct {
    u16 h0;
    u8 pad2[2];
    s32 w4;
    s32 w8;
    u8 padc[8];
    s16 h14;
    u8 pad16[2];
} Blk020811AC;

extern void sub_02081a18(void);
extern void sub_02005CE4(u16 *p, u32 n);
extern void sub_02000e3c(s32, s32, s32);
extern void sub_02001fcc(s32);
extern void sub_02000e20(s32);
extern void sub_020016d8(s32);
extern void sub_02049f5c(Blk020811AC *);
extern void sub_0204cba0(u16, u16, s32);
extern void sub_0204cbb4(u16, u16, u8 *);
extern s32 sub_02002500(void);
extern s32 sub_020027c0(void);
extern s32 sub_020024ac(void);
extern s32 sub_0200276c(void);
extern s32 sub_02002434(void);
extern s32 sub_020026c0(void);
extern s32 sub_0200238c(void);
extern s32 sub_020025b4(void);
extern s32 sub_020024e0(void);
extern s32 sub_020027a0(void);
extern s32 sub_0200248c(void);
extern s32 sub_0200274c(void);
extern s32 sub_020023ec(void);
extern s32 sub_02002640(void);
extern s32 sub_0200233c(void);
extern s32 sub_02002534(void);
extern void sub_02003434(void *, s32, s32);
extern void sub_02003364(void *, s32, s32);
extern void sub_02003294(void *, s32, s32);
extern void sub_020031c4(void *, s32, s32);
extern void sub_020033cc(void *, s32, s32);
extern void sub_020032fc(void *, s32, s32);
extern void sub_0200322c(void *, s32, s32);
extern void sub_0200315c(void *, s32, s32);
extern void sub_020030f4(void *, s32, s32);
extern void sub_02003024(void *, s32, s32);
extern void sub_02002f54(void *, s32, s32);
extern void sub_02002e84(void *, s32, s32);
extern void sub_0200308c(void *, s32, s32);
extern void sub_02002fbc(void *, s32, s32);
extern void sub_02002eec(void *, s32, s32);
extern void sub_02002e1c(void *, s32, s32);
extern void sub_02003758(void *, s32, s32);
extern void sub_020036f0(void *, s32, s32);
extern u8 data_021EDB70[];
extern u8 data_02127194[];
extern u8 data_02126F9C[];
extern s32 g_arm9_02126F94[];
extern s32 data_0214C328;

void func_arm9_020811AC(void)
{
    Blk020811AC blk = {0};
    u32 t;

    sub_02081a18();
    if (data_0214C328 != 0) {
        sub_02005CE4((u16 *)data_021EDB70, 0x600);
    }

    /* mode 0: BG engine A, DISPCNT bit 8 */
    if (g_arm9_02126F94[1] == 0) {
        sub_02000e3c(1, 0, 0);
        sub_02001fcc(0x40);
        t = reg_G2_BG0CNT;
        t = (t & 0x43) | 0x400;
        reg_G2_BG0CNT = t;
        t = reg_G2_BG0CNT;
        t &= ~3;
        reg_G2_BG0CNT = t;
        reg_G2_BG0OFS = 0;
        if (data_0214C328 != 0) {
            blk.w4 = (s32)data_02127194;
            blk.w8 = sub_02002500();
            blk.h14 = 0x2000;
            sub_02049f5c(&blk);
            blk.w4 = (s32)data_021EDB70;
            blk.w8 = sub_020027c0();
            blk.h14 = 0x600;
            sub_02049f5c(&blk);
            sub_0204cba0(0, 0x1f8, (s32)data_02126F9C);
        } else {
            sub_02003434(data_021EDB70, 0, 0x600);
            sub_020030f4(data_02127194, 0, 0x2000);
            sub_02003758(data_02126F9C, 0, 0x1f8);
        }
        reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x100;
    }

    /* mode 1: BG engine A, DISPCNT bit 9 */
    if (g_arm9_02126F94[1] == 1) {
        sub_02000e3c(1, 0, 0);
        sub_02001fcc(0x40);
        t = reg_G2_BG1CNT;
        t = (t & 0x43) | 0x400;
        reg_G2_BG1CNT = t;
        t = reg_G2_BG1CNT;
        t &= ~3;
        reg_G2_BG1CNT = t;
        reg_G2_BG1OFS = 0;
        if (data_0214C328 != 0) {
            blk.w4 = (s32)data_02127194;
            blk.w8 = sub_020024ac();
            blk.h14 = 0x2000;
            sub_02049f5c(&blk);
            blk.w4 = (s32)data_021EDB70;
            blk.w8 = sub_0200276c();
            blk.h14 = 0x600;
            sub_02049f5c(&blk);
            sub_0204cba0(0, 0x1f8, (s32)data_02126F9C);
        } else {
            sub_02003364(data_021EDB70, 0, 0x600);
            sub_02003024(data_02127194, 0, 0x2000);
            sub_02003758(data_02126F9C, 0, 0x1f8);
        }
        reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x200;
    }

    /* mode 2: BG engine A, DISPCNT bit 10 */
    if (g_arm9_02126F94[1] == 2) {
        sub_02000e3c(1, 0, 0);
        sub_02001fcc(0x40);
        t = reg_G2_BG2CNT;
        t = (t & 0x43) | 0x400;
        reg_G2_BG2CNT = t;
        t = reg_G2_BG2CNT;
        t &= ~3;
        reg_G2_BG2CNT = t;
        reg_G2_BG2OFS = 0;
        if (data_0214C328 != 0) {
            blk.w4 = (s32)data_02127194;
            blk.w8 = sub_02002434();
            blk.h14 = 0x2000;
            sub_02049f5c(&blk);
            blk.w4 = (s32)data_021EDB70;
            blk.w8 = sub_020026c0();
            blk.h14 = 0x600;
            sub_02049f5c(&blk);
            sub_0204cba0(0, 0x1f8, (s32)data_02126F9C);
        } else {
            sub_02003294(data_021EDB70, 0, 0x600);
            sub_02002f54(data_02127194, 0, 0x2000);
            sub_02003758(data_02126F9C, 0, 0x1f8);
        }
        reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x400;
    }

    /* mode 3: BG engine A, DISPCNT bit 11 */
    if (g_arm9_02126F94[1] == 3) {
        sub_02000e3c(1, 0, 0);
        sub_02001fcc(0x40);
        t = reg_G2_BG3CNT;
        t = (t & 0x43) | 0x400;
        reg_G2_BG3CNT = t;
        t = reg_G2_BG3CNT;
        t &= ~3;
        reg_G2_BG3CNT = t;
        reg_G2_BG3OFS = 0;
        if (data_0214C328 != 0) {
            blk.w4 = (s32)data_02127194;
            blk.w8 = sub_0200238c();
            blk.h14 = 0x2000;
            sub_02049f5c(&blk);
            blk.w4 = (s32)data_021EDB70;
            blk.w8 = sub_020025b4();
            blk.h14 = 0x600;
            sub_02049f5c(&blk);
            sub_0204cba0(0, 0x1f8, (s32)data_02126F9C);
        } else {
            sub_020031c4(data_021EDB70, 0, 0x600);
            sub_02002e84(data_02127194, 0, 0x2000);
            sub_02003758(data_02126F9C, 0, 0x1f8);
        }
        reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | 0x800;
    }

    /* mode 4: BG engine B, DISPCNT bit 8 */
    if (g_arm9_02126F94[1] == 4) {
        sub_02000e20(0);
        sub_020016d8(0x80);
        t = reg_G2S_DB_BG0CNT;
        t = (t & 0x43) | 0x400;
        reg_G2S_DB_BG0CNT = t;
        t = reg_G2S_DB_BG0CNT;
        t &= ~3;
        reg_G2S_DB_BG0CNT = t;
        reg_G2S_DB_BG0OFS = 0;
        if (data_0214C328 != 0) {
            blk.w4 = (s32)data_02127194;
            blk.w8 = sub_020024e0();
            blk.h14 = 0x2000;
            sub_02049f5c(&blk);
            blk.w4 = (s32)data_021EDB70;
            blk.w8 = sub_020027a0();
            blk.h14 = 0x600;
            sub_02049f5c(&blk);
            sub_0204cbb4(0, 0x1f8, data_02126F9C);
        } else {
            sub_020033cc(data_021EDB70, 0, 0x600);
            sub_0200308c(data_02127194, 0, 0x2000);
            sub_020036f0(data_02126F9C, 0, 0x1f8);
        }
        reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~0x1f00) | 0x100;
    }

    /* mode 5: BG engine B, DISPCNT bit 9 */
    if (g_arm9_02126F94[1] == 5) {
        sub_02000e20(0);
        sub_020016d8(0x80);
        t = reg_G2S_DB_BG1CNT;
        t = (t & 0x43) | 0x400;
        reg_G2S_DB_BG1CNT = t;
        t = reg_G2S_DB_BG1CNT;
        t &= ~3;
        reg_G2S_DB_BG1CNT = t;
        reg_G2S_DB_BG1OFS = 0;
        if (data_0214C328 != 0) {
            blk.w4 = (s32)data_02127194;
            blk.w8 = sub_0200248c();
            blk.h14 = 0x2000;
            sub_02049f5c(&blk);
            blk.w4 = (s32)data_021EDB70;
            blk.w8 = sub_0200274c();
            blk.h14 = 0x600;
            sub_02049f5c(&blk);
            sub_0204cbb4(0, 0x1f8, data_02126F9C);
        } else {
            sub_020032fc(data_021EDB70, 0, 0x600);
            sub_02002fbc(data_02127194, 0, 0x2000);
            sub_020036f0(data_02126F9C, 0, 0x1f8);
        }
        reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~0x1f00) | 0x200;
    }

    /* mode 6: BG engine B, DISPCNT bit 10 */
    if (g_arm9_02126F94[1] == 6) {
        sub_02000e20(0);
        sub_020016d8(0x80);
        t = reg_G2S_DB_BG2CNT;
        t = (t & 0x43) | 0x400;
        reg_G2S_DB_BG2CNT = t;
        t = reg_G2S_DB_BG2CNT;
        t &= ~3;
        reg_G2S_DB_BG2CNT = t;
        reg_G2S_DB_BG2OFS = 0;
        if (data_0214C328 != 0) {
            blk.w4 = (s32)data_02127194;
            blk.w8 = sub_020023ec();
            blk.h14 = 0x2000;
            sub_02049f5c(&blk);
            blk.w4 = (s32)data_021EDB70;
            blk.w8 = sub_02002640();
            blk.h14 = 0x600;
            sub_02049f5c(&blk);
            sub_0204cbb4(0, 0x1f8, data_02126F9C);
        } else {
            sub_0200322c(data_021EDB70, 0, 0x600);
            sub_02002eec(data_02127194, 0, 0x2000);
            sub_020036f0(data_02126F9C, 0, 0x1f8);
        }
        reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~0x1f00) | 0x400;
    }

    /* mode 7: BG engine B, DISPCNT bit 11 */
    if (g_arm9_02126F94[1] != 7) {
        return;
    }
    sub_02000e20(0);
    sub_020016d8(0x80);
    t = reg_G2S_DB_BG3CNT;
    t = (t & 0x43) | 0x400;
    reg_G2S_DB_BG3CNT = t;
    t = reg_G2S_DB_BG3CNT;
    t &= ~3;
    reg_G2S_DB_BG3CNT = t;
    reg_G2S_DB_BG3OFS = 0;
    if (data_0214C328 != 0) {
        blk.w4 = (s32)data_02127194;
        blk.w8 = sub_0200233c();
        blk.h14 = 0x2000;
        sub_02049f5c(&blk);
        blk.w4 = (s32)data_021EDB70;
        blk.w8 = sub_02002534();
        blk.h14 = 0x600;
        sub_02049f5c(&blk);
        sub_0204cbb4(0, 0x1f8, data_02126F9C);
    } else {
        sub_0200315c(data_021EDB70, 0, 0x600);
        sub_02002e1c(data_02127194, 0, 0x2000);
        sub_020036f0(data_02126F9C, 0, 0x1f8);
    }
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~0x1f00) | 0x800;
}
