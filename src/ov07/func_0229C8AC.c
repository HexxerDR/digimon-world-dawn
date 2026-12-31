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
} Desc0229C8AC;

typedef struct {
    u8 pad0[0x6b];
    u8 b6b;
    u8 pad1;
    u8 b6d;
} Sub0229C8AC;

typedef struct {
    u8 pad0[0x30];
    s32 h30;
    u8 pad1[0x38 - 0x34];
    u8 b38;
    u8 pad2[0x54 - 0x39];
    Sub0229C8AC *sub;
} Obj0229C8AC;

void sub_02007528(void *, u8, s32);
void sub_02030d44(s32, u8 *);
void sub_02069768(s32, Desc0229C8AC *);

void func_ov07_0229C8AC(Obj0229C8AC *o)
{
    Desc0229C8AC d;

    sub_02007528(&d, 0, 0x30);
    sub_02030d44(o->h30, (u8 *)o->sub + 0x50);
    o->sub->b6b = 0xff;
    o->sub->b6d = 0xff;
    d.f0c = (s32)o->sub + 0x50;
    d.f00 = o->b38;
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
