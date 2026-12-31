#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 f00;
    u8 pad01;
    u16 f02;
    u16 f04;
    u16 f06;
    u16 f08;
    u8 pad0a[2];
    s32 f0c;
    u16 f10;
    u16 f12;
    u16 f14;
    u16 f16;
    u8 pad18[0xa];
    u16 f22;
    u16 f24;
    u16 f26;
    u16 f28;
    u16 f2a;
    u8 f2c;
    u8 pad2d[3];
} Desc02296600;

typedef struct {
    u8 pad[0x1c4];
    s32 v;
} Sub02296600;

typedef struct {
    u8 pad0[0x24];
    Sub02296600 *sub;
    u8 pad1[0x80 - 0x28];
    u8 b;
} Obj02296600;

void sub_02007528(void *, u8, s32);
void sub_02069768(s32, Desc02296600 *);

void func_ov07_02296600(Obj02296600 *o)
{
    Desc02296600 d;

    sub_02007528(&d, 0, 0x30);
    d.f0c = o->sub->v;
    d.f00 = o->b;
    d.f02 = 1;
    d.f04 = 5;
    d.f06 = 1;
    d.f08 = 1;
    d.f10 = 0;
    d.f12 = 1;
    d.f14 = 2;
    d.f16 = 0xe;
    d.f24 = 2;
    d.f26 = 0x50;
    d.f28 = 2;
    d.f2a = 1;
    d.f22 = 2;
    d.f2c = 1;
    sub_02069768(0, &d);
}
