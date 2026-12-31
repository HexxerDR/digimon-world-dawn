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
} Desc0229C710;

typedef struct {
    u8 pad0[0x6b];
    u8 b6b;
    u8 pad1;
    u8 b6d;
} Sub0229C710;

typedef struct {
    u8 pad0[0x30];
    s32 h30;
    u8 pad1[0x35 - 0x34];
    u8 b35;
    u8 pad2[0x54 - 0x36];
    Sub0229C710 *sub;
} Obj0229C710;

void sub_020688c0(s32, Desc0229C710 *);
void sub_02030d44(s32, u8 *);

void func_ov07_0229C710(Obj0229C710 *o)
{
    Desc0229C710 d;

    sub_02030d44(o->h30, (u8 *)o->sub + 0x50);
    o->sub->b6b = 0xff;
    o->sub->b6d = 0xff;
    d.f08 = (s32)o->sub + 0x50;
    d.f00 = o->b35;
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
