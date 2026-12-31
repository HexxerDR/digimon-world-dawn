#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x1c]; s32 f1c; s8 f20; s8 f21; u8 pad22[2]; s32 f24; } Obj02295430;
typedef struct { u16 a; u16 pad; s32 b; s32 c; s8 d; u8 padd[3]; s32 e; s32 f; s32 g; s32 h; u16 i; u16 j; u16 k; u16 l; u16 m; u16 padm; s32 n; } Cfg02295430;
extern s8 sub_0204e8d4(s32, s32, s8);
extern s8 sub_0204f510(Cfg02295430 *);
extern s32 sub_0207a944(u16, s16, s16, u16, u16);
extern void sub_0207d260(s32, u16);
extern void sub_0207d320(s32, u16);

void func_ov06_02295430(Obj02295430 *o)
{
    Cfg02295430 c;
    o->f1c = 0;
    o->f20 = sub_0204e8d4(0x97, -1, 1);
    c.c = 4;
    c.a = 0;
    c.b = 0;
    c.d = o->f20;
    c.e = 0;
    c.f = 0x30;
    c.g = 0x20;
    c.h = 0x10;
    c.i = 0;
    c.j = 0;
    c.k = 0x9e;
    c.l = 0xffff;
    c.m = 0xffff;
    c.n = 0;
    o->f21 = sub_0204f510(&c);
    o->f24 = sub_0207a944(0x25b, 0x48, 0, 3, 0);
    sub_0207d260(o->f24, 1);
    sub_0207d320(o->f24, 1);
}
