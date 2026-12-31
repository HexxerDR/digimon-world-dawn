#include "types.h"

/* The aligned data_022AA55C switches the global optimizer off for this function (docs/RECIPES.md): the window slot win
   stays in r4 and x is shifted at run time. Original bug kept (bugs.md): msg has no initialiser, so a mode outside
   0..5 passes the caller's r5 to sub_02051724. */
typedef struct {
    u16 a;
    s32 b;
    u32 c;
    s8 d;
    s32 e;
    s32 f;
    s32 g;
    s32 h;
    u16 i;
    u16 j;
    u16 k;
    u16 l;
    u16 m;
    u32 n;
} S22A5A24;

extern u8 data_022AA55C[] __attribute__((aligned(4)));
u8 sub_0204e8d4(s32, s32, s8);
u8 sub_0204f510(S22A5A24 *);
void sub_0204fe74(u8, s32, s32, s32, s32, s32);
void sub_02051724(u8, s32, s32, s32, s32, s32, u16, s32, s32);
u32 sub_0203d714(void *, s32);

typedef struct {
    u8 pad0[0x92];
    u8 b92[6];
    s8 b98[6];
    u8 pad9e[0xa2 - 0x9e];
    u16 ha2;
} O22A5A24;

void func_ov13_022A5A24(O22A5A24 *p, s32 mode)
{
    S22A5A24 s;
    s32 win = 4;
    s32 x;
    u32 msg;
    s32 t;
    if (!(p->ha2 & 0x10)) {
        p->ha2 |= 0x10;
        t = 0;
        p->b98[win] = sub_0204e8d4(0x68, -1, t);
        s.a = 0;
        s.b = 0;
        s.c = 0;
        s.d = p->b98[win];
        s.e = 0;
        s.f = 0;
        s.g = 0x20;
        s.h = 4;
        s.j = 0;
        s.i = 0;
        s.k = 0x80;
        s.l = 0;
        s.m = 0xffff;
        s.n = 0;
        p->b92[win] = sub_0204f510(&s);
    }
    x = 0;
    if (mode == 0) {
        msg = sub_0203d714(data_022AA55C, 0x13);
    }
    if (mode == 1) {
        msg = sub_0203d714(data_022AA55C, 0x14);
    }
    if (mode == 2) {
        msg = sub_0203d714(data_022AA55C, 0x11);
    }
    if (mode == 3) {
        msg = sub_0203d714(data_022AA55C, 0x12);
    }
    if (mode == 4) {
        msg = sub_0203d714(data_022AA55C, 0x23);
    }
    if (mode == 5) {
        msg = sub_0203d714(data_022AA55C, 0x24);
    }
    sub_0204fe74(p->b92[win], -1, -1, -1, -1, 0xffff);
    sub_02051724(p->b92[win], 2, 1, 0x20, 2, msg, x * 2, 2, 0x80);
}
