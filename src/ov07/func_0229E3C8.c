#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[0x20];
    u16 h20;
    u8 pad1[0x4c - 0x22];
    s32 w4c;
    s32 w50;
    s32 w54;
    s32 w58;
} In0229E3C8;

typedef struct {
    s16 h0;
    s16 h2;
    s16 h4;
    s16 h6;
    u8 pad0[0x14 - 8];
    In0229E3C8 *p14;
} G0229E3C8;

typedef struct {
    u8 pad0[2];
    s16 h2;
} Spr0229E3C8;

extern G0229E3C8 g_022A4880;

void sub_0202eb88(s32);
void func_021FC63C(s32, s32);
void sub_02060494(s32);
void sub_022a02c0(void);
void sub_022a04c0(void);
void sub_022a2ec0(void);
void sub_022a0814(void);
void sub_022a0920(void);
void sub_0205b154(s32, s32);
void sub_0207a6a4(s32, s32, s32, s32, s32, s32);
void sub_0207d260(s32, u16);
void sub_0207a7f0(s32, s32, s32, s32, s32, s32);
void sub_0207d298(s32, u16);
s32 sub_0207a944(u16, s32, s32, s32, u16);
void sub_0207c21c(s32, s32);
void sub_022a3b38(void);
void sub_022a3a70(void);
Spr0229E3C8 *sub_0207c2f4(s32);
void sub_0229ffd8(void);
void sub_0204c19c(void);
void sub_0204c1b4(void);

void func_ov07_0229E3C8(void)
{
    In0229E3C8 *p;

    sub_0202eb88(8);
    func_021FC63C(0x200, -1);
    func_021FC63C(-1, 0x200);
    sub_02060494(0x40);
    p = g_022A4880.p14;
    sub_022a02c0();
    sub_022a04c0();
    sub_022a2ec0();
    sub_022a0814();
    sub_022a0920();
    g_022A4880.h0 = -0xd0;
    sub_0205b154(-0xd0,g_022A4880.h4);
    sub_0207a6a4(0x18a, 0xa4, 0xb0, 0xc, 0, 0x10);
    sub_0207d260(0x10, 0);
    sub_0207a6a4(0x1e8, 0, 0, 0, 0, 0);
    sub_0207a7f0(0x1e8, 0, 0x120, 0, 0, 0);
    sub_0207a6a4(0x247, 0x48, -0x90, 5, 0, 5);
    sub_0207d260(5, 1);
    sub_0207a7f0(0x247, g_022A4880.h2 + 0x48, g_022A4880.h6 + 0x90, 1, 0, 1);
    sub_0207d298(5, 0);
    p->w4c = sub_0207a944(0x241, 0, 0, 2, 0);
    p->w50 = sub_0207a944(0x242, 0, 0, 2, 0);
    p->w54 = sub_0207a944(0x243, 0, 0, 2, 0);
    p->w58 = sub_0207a944(0x244, 0, 0, 2, 0);
    sub_0207a6a4(0x246, 0x4e, 0x5c, 7, 0, 0xa);
    sub_0207a6a4(0x245, 0x44, 0x3a, 8, 0, 0xb);
    sub_0207c21c(0xb, 0x10);
    sub_0207d260(0xb, 1);
    sub_022a3b38();
    sub_022a3a70();
    sub_0207c2f4(6)->h2 = 0x98;
    sub_0207c2f4(7)->h2 = 0x98;
    sub_0207c2f4(8)->h2 = 0x98;
    sub_0207c2f4(9)->h2 = 0x98;
    sub_0207a6a4(0x16c, 0xc, 0xa8, 0xa, 0, 0xe);
    sub_0207a6a4(0x16d, 0x44, 0xa8, 0xa, 0, 0x11);
    sub_0229ffd8();
    sub_0204c19c();
    sub_0204c1b4();
    p->h20 = p->h20 + 1;
}
