#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 f00;
    u8 pad01;
    u16 f02;
    u16 f04;
    u8 pad06[2];
    s32 f08;
    u16 f0c;
    u16 f0e;
    u8 pad10[2];
    u16 f12;
    u16 f14;
    u16 f16;
    u16 f18;
    u16 f1a;
    u16 f1c;
    u16 f1e;
    u16 f20;
    u16 f22;
    u16 f24;
    u16 f26;
    u16 f28;
} Desc02296564;

typedef struct {
    u8 pad[0x1c4];
    s32 v;
} Sub02296564;

typedef struct {
    u8 pad0[0x24];
    Sub02296564 *sub;
    u8 pad1[0x7f - 0x28];
    u8 b;
} Obj02296564;

void sub_020688c0(s32, Desc02296564 *);

void func_ov07_02296564(Obj02296564 *o)
{
    Desc02296564 d;

    d.f08 = o->sub->v;
    d.f00 = o->b;
    d.f02 = 1;
    d.f04 = 1;
    d.f0c = 0;
    d.f0e = 1;
    d.f12 = 2;
    d.f14 = 0xe;
    d.f16 = 0;
    d.f18 = 0;
    d.f1a = 0;
    d.f1c = 0;
    d.f1e = 0;
    d.f20 = 2;
    d.f22 = 2;
    d.f24 = 0x50;
    d.f26 = 2;
    d.f28 = 9;
    sub_020688c0(0, &d);
}
