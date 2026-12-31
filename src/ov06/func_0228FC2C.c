#include "types.h"
#include "ov06_v.h"

typedef struct { u8 pad0[0x1c]; s32 f1c; s32 f20; s32 f24; s32 f28; s8 f2c; u8 f2d; u8 pad2e[2]; s32 f30; } Obj0228FC2C;
typedef struct { u16 a; u16 pad; s32 b; s32 c; s8 d; u8 padd[3]; s32 e; s32 f; s32 g; s32 h; u16 i; u16 j; u16 k; u16 l; u16 m; u16 padm; s32 n; } Cfg0228FC2C;
extern u8 g_022987a0[];
extern u8 g_022987e0[];
extern s8 sub_0204e95c(s32, s32, s8);
extern s8 sub_0204f510(Cfg0228FC2C *);
extern s32 sub_020cf314(void *, s32, s32, s32);
extern void sub_020cf668(s32, void *);
extern void sub_020cf7c0(s32, s32);
extern void sub_0228fba8(Obj0228FC2C *);

void func_ov06_0228FC2C(Obj0228FC2C *o, s32 n)
{
    Cfg0228FC2C c;
    o->f20 = 0;
    o->f1c = 1;
    o->f28 = n;
    o->f24 = n;
    if (n >= 1) {
        o->f24 = 1;
    } else if (n <= 0) {
        o->f24 = 0;
    }
    o->f2c = -1;
    o->f2d = 0xff;
    o->f2c = sub_0204e95c(100, -1, 1);
    c.a = 3;
    c.b = 0;
    c.c = 1;
    c.d = o->f2c;
    c.e = 0;
    c.f = 0;
    c.g = 0x20;
    c.h = 6;
    c.i = 0;
    c.j = 0;
    c.k = 0xffff;
    c.l = 0x38;
    c.m = 0xffff;
    c.n = 0;
    o->f2d = sub_0204f510(&c);
    o->f30 = -1;
    o->f30 = sub_020cf314(g_022987a0, 4, 0, 1);
    sub_020cf668(o->f30, g_022987e0);
    sub_020cf7c0(o->f30, o->f24);
    sub_0228fba8(o);
}
