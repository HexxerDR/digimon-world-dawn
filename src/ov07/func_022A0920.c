#include "types.h"
#include "ov07_u.h"

typedef struct {
    s32 f00;
    s32 f04;
    s32 f08;
    s32 f0c;
    s32 f10;
    u16 f14;
    u16 f16;
} Desc022A0920;

typedef struct {
    u8 b0;
    u8 b1;
    u16 h2;
    u16 h4;
    u16 h6;
    u16 h8;
    u16 ha;
    u16 hc;
    u16 he;
    u16 h10;
    u16 h12;
    s32 w14;
    u16 h18;
    u16 h1a;
} Desc2022A0920;

typedef struct {
    u8 pad0[0xc];
    s32 c;
    s32 x10;
    s32 x14;
} Inf022A0920;

typedef struct {
    s16 h0;
    s16 h2;
    s16 h4;
    u8 pad6[0x58 - 6];
    s32 w58;
    u8 pad5c[0x64 - 0x5c];
    Inf022A0920 *i64;
    Inf022A0920 *i68;
    Inf022A0920 *i6c;
} G022A0920;

extern G022A0920 g_022A4880;

s32 sub_0200238c(void);
void sub_02049f5c(Desc022A0920 *);
u32 sub_0207e2e4(s32, Inf022A0920 *);
void sub_0204cba0(s32, u16, s32);
void sub_0204a3a4(Desc2022A0920 *);
void sub_0205b154(s32, s32);
void sub_0205b1a4(s32, s32);
void sub_0205b1ec(u8);

void func_ov07_022A0920(void)
{
    Inf022A0920 *inf;
    Desc022A0920 d = {0};
    Desc2022A0920 e = {0};

    inf = g_022A4880.i68;
    d.f04 = inf->x14;
    d.f08 = sub_0200238c();
    d.f14 = inf->x10;
    sub_02049f5c(&d);
    inf = g_022A4880.i64;
    sub_0204cba0(0x100, sub_0207e2e4(g_022A4880.w58, inf) >> 1, inf->c);
    e.b0 = 3;
    e.h2 = 0;
    e.h4 = 0;
    e.h6 = 0;
    e.h8 = 0;
    e.ha = 0;
    e.hc = 0;
    e.he = 0x20;
    e.h10 = 0x20;
    e.w14 = (s32)g_022A4880.i6c + 0xc;
    e.h18 = 0x20;
    e.h1a = 0x20;
    sub_0204a3a4(&e);
    g_022A4880.h0 = -0x60;
    g_022A4880.h4 = 0x2e;
    sub_0205b154(-0x60, 0x2e);
    sub_0205b1a4(100, 100);
    sub_0205b1ec(0);
}
