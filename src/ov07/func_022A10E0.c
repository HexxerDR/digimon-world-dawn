#include "types.h"
#include "ov07_u.h"

typedef struct {
    s16 f00;
    s16 f02;
    s16 f04;
    u16 f06;
    u16 f08;
    u16 f0a;
    u16 f0c;
    u8 pad0e[2];
    s32 f10;
    s16 f14;
    s16 f16;
} Desc022A10E0;

typedef struct {
    u8 pad0[0x24];
    s32 h24;
    s32 h28;
    u8 pad1[0x64 - 0x2c];
    s8 a;
    u8 pad2;
    s16 b;
    u8 pad3[2];
    s16 c;
} Obj022A10E0;

s32 sub_0207a944(u16, s16, s16, s32, u16);
s32 sub_020774a4(s32, Desc022A10E0 *);

void func_ov07_022A10E0(Obj022A10E0 *o)
{
    Desc022A10E0 d;

    o->h24 = sub_0207a944(0x15c, 0, 0, 1, 0);
    d.f00 = o->b;
    d.f02 = o->a;
    d.f04 = o->c + o->a;
    d.f06 = 0xe8;
    d.f08 = 0x10;
    d.f0a = 0x10;
    d.f0c = 0x80;
    d.f10 = o->h24;
    d.f14 = 0;
    d.f16 = -8;
    o->h28 = sub_020774a4(0, &d);
}
