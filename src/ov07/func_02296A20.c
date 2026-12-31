#include "types.h"
#include "ov07_oc.h"

typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 pad1[0x22 - 8];
    s16 h22;
    u8 pad2[0x2c - 0x24];
    s32 w2c;
} Sub02296A20;

typedef struct {
    u8 pad0[0x1c4];
    Sub02296A20 *p1c4;
} Mid02296A20;

typedef struct {
    u8 pad0[0x24];
    Mid02296A20 *p24;
    u8 pad1[0x7f - 0x28];
    u8 b7f;
    u8 pad2;
    u8 b81;
    u8 b82;
    u8 b83;
} Obj02296A20;

typedef struct {
    u8 pad0[0x2c];
    u8 b2c;
} Ent02296A20;

typedef struct {
    u8 f00;
    u8 pad01;
    u16 f02;
    u16 f04;
    u8 pad06[2];
    Sub02296A20 *f08;
    u16 f0c;
    u16 f0e;
    u16 f10;
    u16 f12;
    u16 f14;
    u8 pad16[2];
} DescA02296A20;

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
} DescB02296A20;

typedef struct {
    u8 f00;
    u8 pad01;
    u16 f02;
    u16 f04;
    u16 f06;
    u16 f08;
    u8 pad0a[2];
    Sub02296A20 *f0c;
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
} DescC02296A20;

Ent02296A20 *func_02032BA4(s32);
void sub_0206e1fc(s32, DescA02296A20 *);
void sub_0206de4c(s32, DescB02296A20 *);
void sub_02007528(void *, u8, s32);
void sub_02069768(s32, DescC02296A20 *);
void func_ov07_02296974(s16 a0, u8 a1, s32 a2, s16 a3, u16 a4, s32 a5, u16 a6);

void func_ov07_02296A20(Obj02296A20 *o)
{
    Ent02296A20 *e;
    DescB02296A20 b;
    DescA02296A20 a;
    DescC02296A20 c;

    e = func_02032BA4(o->p24->p1c4->w4);
    a.f08 = o->p24->p1c4;
    a.f00 = o->b82;
    a.f02 = 0;
    a.f04 = 0;
    a.f0c = 2;
    a.f0e = 2;
    a.f10 = 1;
    a.f12 = 2;
    a.f14 = 0;
    sub_0206e1fc(0, &a);
    b.f0a = o->p24->p1c4->h22;
    b.f0c = o->p24->p1c4->w2c;
    b.f00 = o->b81;
    b.f02 = 1;
    b.f04 = 4;
    b.f06 = 1;
    b.f08 = 1;
    b.f10 = 3;
    b.f12 = 1;
    b.f14 = 2;
    b.f16 = 0xc1;
    b.f18 = 2;
    b.f1a = 0;
    sub_0206de4c(0, &b);
    func_ov07_02296974(e->b2c, o->b83, 2, 1, 0x177, 2, 0);
    sub_02007528(&c, 0, 0x30);
    c.f0c = o->p24->p1c4;
    c.f00 = o->b7f;
    c.f02 = 1;
    c.f04 = 5;
    c.f06 = 1;
    c.f08 = 1;
    c.f10 = 0;
    c.f12 = 1;
    c.f14 = 2;
    c.f16 = 0xe;
    c.f24 = 2;
    c.f26 = 0x50;
    c.f28 = 2;
    c.f2a = 1;
    c.f22 = 2;
    c.f2c = 1;
    sub_02069768(0, &c);
}
