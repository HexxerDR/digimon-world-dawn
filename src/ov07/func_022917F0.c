#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[0x22];
    s16 h22;
    u8 pad1[0x2c - 0x24];
    s32 w2c;
} Src022917F0;

typedef struct {
    u8 f00;
    u8 pad01;
    u16 f02;
    u16 f04;
    u8 pad06[2];
    Src022917F0 *f08;
    u16 f0c;
    u16 f0e;
    u16 f10;
    u16 f12;
    u16 f14;
    u8 pad16[2];
} DescA022917F0;

typedef struct {
    u8 f00;
    u8 pad01;
    u16 f02;
    u16 f04;
    u16 f06;
    u16 f08;
    s16 f0a;
    s32 f0c;
    u16 f10;
    u16 f12;
    u16 f14;
    u16 f16;
    u16 f18;
    u16 f1a;
} DescB022917F0;

typedef struct {
    u8 f00;
    u8 pad01;
    u16 f02;
    u16 f04;
    u16 f06;
    u16 f08;
    u8 pad0a[2];
    Src022917F0 *f0c;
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
} DescC022917F0;

typedef struct {
    u8 pad0[0x1c];
    u8 *p1c;
    u8 pad1[0x24 - 0x20];
    Src022917F0 *p24;
    s16 h28;
    u8 pad2[0x2d - 0x2a];
    u8 b2d;
    u8 pad3;
    u8 b2f;
    u8 b30;
    u8 b31;
} Obj022917F0;

void sub_0206e1fc(s32, DescA022917F0 *);
void sub_0206de4c(s32, DescB022917F0 *);
void sub_02007528(void *, u8, s32);
void sub_02069768(s32, DescC022917F0 *);
void sub_02291fd0(u8 *, s16, u8, s32, s32, s32, s32, s32);

void func_ov07_022917F0(Obj022917F0 *o)
{
    DescB022917F0 b;
    DescA022917F0 a;
    DescC022917F0 c;

    a.f08 = o->p24;
    a.f00 = o->b30;
    a.f02 = 0;
    a.f04 = 0;
    a.f0c = 0;
    a.f0e = 2;
    a.f10 = 0x338;
    a.f12 = 2;
    a.f14 = 0;
    sub_0206e1fc(0, &a);
    b.f0a = o->p24->h22;
    b.f0c = o->p24->w2c;
    b.f00 = o->b2f;
    b.f02 = 1;
    b.f04 = 4;
    b.f06 = 1;
    b.f08 = 1;
    b.f10 = 1;
    b.f12 = 2;
    b.f14 = 2;
    b.f16 = 0x26c;
    b.f18 = 2;
    b.f1a = 0;
    sub_0206de4c(0, &b);
    sub_02007528(&c, 0, 0x30);
    c.f0c = o->p24;
    c.f00 = o->b2d;
    c.f04 = 5;
    c.f12 = 3;
    c.f14 = 4;
    c.f16 = 0xd;
    c.f02 = 1;
    c.f06 = 1;
    c.f08 = 1;
    c.f10 = 2;
    c.f24 = 2;
    c.f26 = 1;
    c.f2a = 1;
    c.f28 = 2;
    c.f22 = 2;
    c.f2c = 0;
    sub_02069768(0, &c);
    sub_02291fd0(o->p1c + 0x3c, o->h28, o->b31, 2, 1, 0x25c, 2, 0);
}
