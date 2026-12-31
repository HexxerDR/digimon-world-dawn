#include "types.h"

typedef struct {
    u16 f0;
    u16 pad2;
    s32 f4;
    s32 f8;
    s8 fc;
    u8 padd[3];
    s32 f10;
    s32 f14;
    s32 f18;
    s32 f1c;
    u16 f20;
    u16 f22;
    u16 f24;
    u16 f26;
    u16 f28;
    u16 pad2a;
    s32 f2c;
} Cfg020E5294;

typedef struct {
    u8 pad0[0x40];
    s8 b40;
    u8 b41;
    u8 b42;
    u8 b43;
} O020E5294;

extern s32 sub_0204e95c(s32, s32, s32);
extern s32 sub_0204f510(Cfg020E5294 *);
extern s32 sub_0203deb4(u16);
extern void sub_02051a04(u8, s32, s16, s32, s16, s32, s32, s32, s32, s32, u16);

void func_arm9_020E5294(O020E5294 *o)
{
    Cfg020E5294 c;

    o->b40 = sub_0204e95c(0x9f, -1, 0xb);
    c.f0 = 3;
    c.f4 = 0x20;
    c.f8 = 7;
    c.fc = o->b40;
    c.f10 = 0x13;
    c.f14 = 2;
    c.f18 = 0xd;
    c.f1c = 0xa;
    c.f20 = 0;
    c.f22 = 0;
    c.f24 = 0xffff;
    c.f26 = 0x50;
    c.f28 = 0xffff;
    c.f2c = 0;
    o->b41 = sub_0204f510(&c);
    sub_02051a04(o->b41, 2, 1, 0xa, 8, sub_0203deb4(0xbe), 0, 0xb, 3, 2, 0);
    o->b42 = 0;
    o->b43 = 0;
}
