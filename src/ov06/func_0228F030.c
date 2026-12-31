#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x38]; s8 f38; u8 f39; } Obj0228F030;
typedef struct { u16 a; u16 pad; s32 b; s32 c; s8 d; u8 padd[3]; s32 e; s32 f; s32 g; s32 h; u16 i; u16 j; u16 k; u16 l; u16 m; u16 padm; s32 n; } Cfg0228F030;
extern s8 sub_0204e95c(s32, s32, s8);
extern s8 sub_0204f510(Cfg0228F030 *);
extern void *sub_0204fbdc(u8);
extern s32 sub_0203d714(void *, s32);
extern void sub_02051724(u8, s32, s16, s8, s32, s32, u16, u16, u16);
extern u8 g_0210d5d0[];

void func_ov06_0228F030(Obj0228F030 *o)
{
    Cfg0228F030 c;
    s32 h;
    o->f38 = sub_0204e95c(0x65, -1, 8);
    c.a = 1;
    c.b = 0;
    c.c = 1;
    c.d = o->f38;
    c.e = 0;
    c.f = 8;
    c.g = 0x20;
    c.h = 4;
    c.i = 0;
    c.j = 0;
    c.k = 0x40;
    c.l = 0xffff;
    c.m = 0xffff;
    c.n = 0;
    o->f39 = sub_0204f510(&c);
    sub_0204fbdc(o->f39);
    h = sub_0203d714(g_0210d5d0, 0x53);
    sub_02051724(o->f39, 2, 1, 0x1c, 2, h, 0, 0, 0x84);
}
