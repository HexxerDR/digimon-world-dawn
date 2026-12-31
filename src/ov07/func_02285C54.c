#include "types.h"
#include "ov07_u.h"

typedef struct {
    u8 f00;
    u8 pad01;
    u16 f02;
    u16 f04;
    u16 f06;
    u16 f08;
    s16 f0a;
    u16 f0c;
    u16 f0e;
    u16 f10;
    u16 f12;
    u16 f14;
    u16 f16;
    u16 f18;
} Desc02285C54;

typedef struct {
    u8 pad0[2];
    s16 x;
    u8 pad1[4];
    s16 y;
} Pos02285C54;

typedef struct {
    u8 pad0[0x2c];
    Pos02285C54 *pos;
    u8 pad1[0x7c - 0x30];
    s16 *tbl;
    u8 pad2[0x85 - 0x80];
    u8 b;
} Obj02285C54;

void sub_020700d8(s32, Desc02285C54 *);

void func_ov07_02285C54(Obj02285C54 *o)
{
    Desc02285C54 d;

    d.f00 = o->b;
    d.f02 = 1;
    d.f04 = 7;
    d.f08 = 1;
    d.f06 = 3;
    d.f0a = o->tbl[o->pos->x + o->pos->y] + 0x56;
    d.f0e = 0;
    d.f10 = 1;
    d.f0c = 2;
    d.f12 = 2;
    d.f14 = 0x51;
    d.f16 = 2;
    d.f18 = 1;
    sub_020700d8(0, &d);
}
