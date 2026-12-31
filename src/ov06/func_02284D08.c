#include "types.h"
#include "ov06_s.h"

typedef struct { u8 pad0[0x2e]; u16 f2e; u8 f30; u8 pad31; u16 f32; u16 f34; u16 f36; s32 f38; u8 pad3c[0xc]; s8 f48; } Obj02284D08;
typedef struct { u16 a; u16 pad; s32 b; s32 c; s8 d; u8 padd[3]; s32 e; s32 f; s32 g; s32 h; u16 i; u16 j; u16 k; u16 l; u16 m; u16 padm; s32 n; } Cfg02284D08;
typedef struct { s16 x; s16 y; s16 w; s16 h; } R02284D08;
extern s8 sub_0204e95c(s32, s32, s8);
extern void sub_02050a04(R02284D08 *, u16, s32);
extern s8 sub_0204f510(Cfg02284D08 *);
extern void sub_02284e60(Obj02284D08 *);
extern void sub_02284f54(Obj02284D08 *);
extern void sub_02284fb4(Obj02284D08 *);
extern void sub_0204bfa4(u8);

void func_ov06_02284D08(Obj02284D08 *o)
{
    Cfg02284D08 c;
    R02284D08 r;
    o->f48 = sub_0204e95c(0xab, -1, 0xe);
    sub_02050a04(&r, o->f2e, 0);
    c.a = 3;
    c.b = r.x;
    c.c = r.y;
    c.d = o->f48;
    c.e = 0;
    c.f = 0;
    c.g = 0x17;
    c.h = 8;
    c.i = 0;
    c.j = 0;
    c.k = 0xffff;
    c.l = 0xffff;
    c.m = 0xffff;
    c.n = 0;
    o->f30 = sub_0204f510(&c);
    o->f32 = 0xffff;
    o->f34 = 0xffff;
    o->f36 = 0xffff;
    o->f38 = 0;
    sub_02284e60(o);
    sub_02284f54(o);
    sub_02284fb4(o);
    sub_0204bfa4(5);
}
