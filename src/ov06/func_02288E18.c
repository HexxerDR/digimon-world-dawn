#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x1c]; s32 f1c; u8 pad20[0x14]; s32 f34; s8 f38; s8 f39; u8 pad3a[2]; s32 f3c; s16 f40; s16 f42; s16 f44; u8 pad46[6]; s32 f4c; } S02288E18;
typedef struct { u16 a; u16 pad; s32 b; s32 c; s8 d; u8 padd[3]; s32 e; s32 f; s32 g; s32 h; u16 i; u16 j; u16 k; u16 l; u16 m; u16 padm; s32 n; } Cfg02288E18;
extern u8 g_02297fe8[];
extern u8 g_02297f18[];
extern s8 sub_0204e95c(s32, s32, s8);
extern s8 sub_0204f510(Cfg02288E18 *);
extern s32 sub_020cf314(void *, s32, s32, s32);
extern void sub_0228998c(S02288E18 *);
extern void sub_02289bf8(S02288E18 *);
extern void sub_020cfe24(s32, s32, s32, s32);

void func_ov06_02288E18(S02288E18 *o)
{
    Cfg02288E18 c;
    o->f1c = 0;
    o->f40 = 0;
    o->f42 = 0;
    o->f44 = 0;
    o->f38 = sub_0204e95c(0x99, -1, 8);
    c.a = 3;
    c.b = 0xb;
    c.c = 0;
    c.d = o->f38;
    c.e = 0xb;
    c.f = 0x18;
    c.g = 0x15;
    c.h = 0x18;
    c.i = 0;
    c.j = 0;
    c.k = 0xffff;
    c.l = 0x90;
    c.m = 0xffff;
    c.n = 0;
    o->f39 = sub_0204f510(&c);
    if (o->f34 == 0) {
        o->f3c = sub_020cf314(g_02297fe8, 0xd, 0, 1);
    } else {
        o->f3c = sub_020cf314(g_02297f18, 0xd, 0, 1);
    }
    sub_0228998c(o);
    sub_02289bf8(o);
    if (o->f4c == 0) {
        sub_020cfe24(o->f3c, 2, 999, 0);
        sub_020cfe24(o->f3c, 3, 999, 0);
        sub_020cfe24(o->f3c, 4, 999, 0);
        sub_020cfe24(o->f3c, 5, 999, 0);
    }
}
