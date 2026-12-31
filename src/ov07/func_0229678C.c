#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 pad1[0x22 - 8];
    s16 h22;
    u8 pad2[0x2c - 0x24];
    s32 w2c;
    u8 pad3[0x54 - 0x30];
    u16 h54;
    u8 pad4[0x76 - 0x56];
    s16 h76;
} Sub0229678C;

typedef struct {
    u8 pad0[0x1c4];
    Sub0229678C *p1c4;
} Mid0229678C;

typedef struct {
    u8 pad0[0x24];
    Mid0229678C *p24;
    u8 pad1[0x7f - 0x28];
    u8 b7f;
    u8 b80;
    u8 b81;
    u8 b82;
    u8 b83;
} Obj0229678C;

typedef struct {
    u8 pad0[0x3d];
    u8 b3d;
} Ent0229678C;

typedef struct {
    u8 f00;
    u8 pad01;
    u16 f02;
    u16 f04;
    u8 pad06[2];
    Sub0229678C *f08;
    u16 f0c;
    u16 f0e;
    u16 f10;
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
} DescA0229678C;

typedef struct {
    u8 f00;
    u8 pad01;
    u16 f02;
    u16 f04;
    u16 f06;
    u16 f08;
    u16 f0a;
    u16 f0c;
    u16 f0e;
    u16 f10;
    u16 f12;
    u16 f14;
    u16 f16;
    u16 f18;
} DescB0229678C;

typedef struct {
    u8 f00;
    u8 pad01;
    u16 f02;
    u16 f04;
    u16 f06;
    u16 f08;
    u8 pad0a[2];
    Sub0229678C *f0c;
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
} DescC0229678C;

Ent0229678C *func_02032BA4(s32);
void sub_0206c64c(s32, DescA0229678C *);
void sub_0206b654(s32, DescB0229678C *);
void sub_02007528(void *, u8, s32);
void sub_02069768(s32, DescC0229678C *);

void func_ov07_0229678C(Obj0229678C *o)
{
    DescC0229678C c;
    DescB0229678C b;
    DescA0229678C a;
    Ent0229678C *e;
    Sub0229678C *in;

    e = func_02032BA4(o->p24->p1c4->w4);
    a.f08 = o->p24->p1c4;
    a.f00 = o->b81;
    a.f02 = 1;
    a.f04 = 0;
    a.f0c = 2;
    a.f10 = 3;
    a.f0e = 4;
    a.f12 = 5;
    a.f14 = 6;
    a.f16 = 7;
    a.f18 = 8;
    a.f1a = 9;
    a.f1c = 10;
    a.f1e = 11;
    a.f20 = 2;
    a.f22 = 1;
    a.f24 = 2;
    a.f26 = 0;
    sub_0206c64c(0, &a);
    in = o->p24->p1c4;
    if (in->h76 >= e->b3d) {
        b.f0a = in->h54;
    } else {
        b.f0a = 0xffff;
    }
    b.f00 = o->b80;
    b.f02 = 0;
    b.f04 = 4;
    b.f06 = 1;
    b.f08 = 1;
    b.f0c = 0;
    b.f10 = 1;
    b.f0e = 2;
    b.f12 = 2;
    b.f14 = 0x50;
    b.f16 = 2;
    b.f18 = 1;
    sub_0206b654(0, &b);
    sub_02007528(&c, 0, 0x30);
    c.f0c = o->p24->p1c4;
    c.f00 = o->b7f;
    c.f02 = 1;
    c.f04 = 5;
    c.f06 = 1;
    c.f08 = 1;
    c.f10 = 3;
    c.f12 = 4;
    c.f14 = 5;
    c.f16 = 0xe;
    c.f24 = 2;
    c.f26 = 0xda;
    c.f28 = 2;
    c.f2a = 1;
    c.f22 = 2;
    c.f2c = 1;
    sub_02069768(0, &c);
}
