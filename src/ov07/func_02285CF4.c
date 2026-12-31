#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 f00;
    u8 pad01;
    s16 f02;
    s16 f04;
    s16 f06;
    s16 f08;
    s16 f0a;
    s16 f0c;
    s16 f0e;
    s16 f10;
    s16 f12;
    s16 f14;
    s16 f16;
    s16 f18;
    s16 f1a;
    s16 f1c;
    s16 f1e;
} Desc02285CF4;

typedef struct {
    u8 pad0[2];
    s16 h2;
    u8 pad1[8 - 4];
    s16 h8;
} Src02285CF4;

typedef struct {
    u8 pad0[0x2c];
    Src02285CF4 *src;
    u8 pad1[0x7c - 0x30];
    s16 *tbl;
    u8 pad2[0x86 - 0x80];
    u8 b86;
    u8 pad3[0x98 - 0x87];
    s16 h98;
} Obj02285CF4;

void sub_02070a90(s32, Desc02285CF4 *);
s16 *sub_020711bc(s32);

void func_ov07_02285CF4(Obj02285CF4 *o)
{
    Desc02285CF4 d;

    d.f00 = o->b86;
    d.f02 = 0;
    d.f04 = 0;
    d.f06 = 2;
    d.f08 = 3;
    d.f0a = 4;
    d.f0c = 5;
    d.f0e = 6;
    d.f10 = 7;
    d.f12 = 8;
    d.f14 = 9;
    d.f16 = 2;
    d.f18 = 1;
    d.f1a = 2;
    d.f1c = 0;
    d.f1e = o->src->h2;
    sub_02070a90(0, &d);
    o->tbl = sub_020711bc(0);
    o->h98 = o->tbl[o->src->h2 + o->src->h8] + 0x56;
}
