#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 pad0[0x22];
    s16 h22;
    u8 pad1[0x2c - 0x24];
    s32 w2c;
} Src0229CB70;

typedef struct {
    u8 f00;
    u8 pad01;
    u16 f02;
    u16 f04;
    u8 pad06[2];
    Src0229CB70 *f08;
    u16 f0c;
    u16 f0e;
    u16 f10;
    u16 f12;
    u16 f14;
    u8 pad16[2];
} DescA0229CB70;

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
} DescB0229CB70;

typedef struct {
    u8 pad0[0x30];
    s32 w30;
    u8 pad1[0x39 - 0x34];
    u8 b39;
    u8 b3a;
    u8 pad2[0x54 - 0x3b];
    u8 *p54;
} Obj0229CB70;

void sub_02030d44(s32, u8 *);
void sub_0206e1fc(s32, DescA0229CB70 *);
void sub_0206de4c(s32, DescB0229CB70 *);

void func_ov07_0229CB70(Obj0229CB70 *o)
{
    DescB0229CB70 b;
    DescA0229CB70 a;

    a.f00 = o->b3a;
    a.f02 = 0;
    a.f04 = 0;
    sub_02030d44(o->w30, o->p54 + 0x50);
    o->p54[0x6b] = 0xff;
    o->p54[0x6d] = 0xff;
    a.f08 = (Src0229CB70 *)(o->p54 + 0x50);
    a.f0c = 1;
    a.f0e = 2;
    a.f10 = 0xd0;
    a.f12 = 2;
    a.f14 = 0;
    sub_0206e1fc(0, &a);
    b.f0a = a.f08->h22;
    b.f0c = a.f08->w2c;
    b.f00 = o->b39;
    b.f02 = 1;
    b.f04 = 4;
    b.f06 = 1;
    b.f08 = 1;
    b.f10 = 0;
    b.f12 = 1;
    b.f14 = 2;
    b.f16 = 0;
    b.f18 = 2;
    b.f1a = 0;
    sub_0206de4c(0, &b);
}
