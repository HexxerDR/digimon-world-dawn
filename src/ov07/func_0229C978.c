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
} Sub0229C978;

typedef struct {
    u8 pad0[0x1c4];
    Sub0229C978 *p1c4;
} Mid0229C978;

typedef struct {
    u8 pad0[0x3d];
    u8 b3d;
} Ent0229C978;

typedef struct {
    u8 f00;
    u8 pad01;
    u16 f02;
    u16 f04;
    u8 pad06[2];
    Sub0229C978 *f08;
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
} DescA0229C978;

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
} DescB0229C978;

typedef struct {
    u8 f00;
    u8 pad01;
    u16 f02;
    u16 f04;
    u16 f06;
    u16 f08;
    u8 pad0a[2];
    Sub0229C978 *f0c;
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
} DescC0229C978;


typedef struct {
    u8 pad0[0x30];
    s32 w30;
    u8 pad1[0x36 - 0x34];
    u8 b36;
    u8 pad2[0x3b - 0x37];
    u8 b3b;
    u8 b3c;
    u8 pad3[0x54 - 0x3d];
    u8 *p54;
} Obj0229C978;

Ent0229C978 *func_02032BA4(s32);
void sub_02030d44(s32, u8 *);
void sub_0206c64c(s32, DescA0229C978 *);
void sub_0206b654(s32, DescB0229C978 *);
void sub_02007528(void *, u8, s32);
void sub_02069768(s32, DescC0229C978 *);

void func_ov07_0229C978(Obj0229C978 *o)
{
    DescC0229C978 c;
    DescB0229C978 b;
    DescA0229C978 a;
    Ent0229C978 *e;

    sub_02030d44(o->w30, o->p54 + 0x50);
    o->p54[0x6b] = 0xff;
    o->p54[0x6d] = 0xff;
    a.f08 = (Sub0229C978 *)(o->p54 + 0x50);
    e = func_02032BA4(a.f08->w4);
    a.f00 = o->b3c;
    a.f0c = 7;
    a.f10 = 8;
    a.f0e = 9;
    a.f02 = 1;
    a.f04 = 0;
    a.f12 = 0;
    a.f14 = 1;
    a.f16 = 2;
    a.f18 = 3;
    a.f1a = 4;
    a.f1c = 5;
    a.f1e = 6;
    a.f20 = 2;
    a.f22 = 1;
    a.f24 = 2;
    a.f26 = 0;
    sub_0206c64c(0, &a);
    if (a.f08->h76 >= e->b3d) {
        b.f0a = a.f08->h54;
    } else {
        b.f0a = 0xffff;
    }
    b.f00 = o->b3b;
    b.f02 = 0;
    b.f04 = 4;
    b.f06 = 1;
    b.f08 = 1;
    b.f0c = 3;
    b.f10 = 4;
    b.f0e = 5;
    b.f12 = 2;
    b.f14 = 0x50;
    b.f16 = 2;
    b.f18 = 1;
    sub_0206b654(0, &b);
    sub_02007528(&c, 0, 0x30);
    c.f0c = (Sub0229C978 *)(o->p54 + 0x50);
    c.f00 = o->b36;
    c.f02 = 1;
    c.f04 = 5;
    c.f06 = 1;
    c.f08 = 1;
    c.f10 = 0;
    c.f12 = 1;
    c.f14 = 2;
    c.f16 = 0xe;
    c.f24 = 2;
    c.f26 = 0xc2;
    c.f28 = 2;
    c.f2a = 1;
    c.f22 = 2;
    c.f2c = 0;
    sub_02069768(0, &c);
}
