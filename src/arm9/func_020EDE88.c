#include "types.h"
#include "arm9_cb.h"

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
} Cfg020EDE88;

typedef struct {
    u8 pad0[0x30];
    s8 b30;
    u8 b31;
} O020EDE88;

extern s8 sub_0204e8d4(s32, s32, u8);
extern s32 sub_0204f510(Cfg020EDE88 *);
extern s32 sub_0203deb4(u16);
extern void sub_02051724(u8, s32, s16, s8, s32, s32, u16, u16, u16);

void func_arm9_020EDE88(O020EDE88 *o)
{
    Cfg020EDE88 c;

    o->b30 = sub_0204e8d4(0x97, -1, 1);
    c.f0 = 0;
    c.f4 = 0;
    c.f8 = 0;
    c.fc = o->b30;
    c.f10 = 0x20;
    c.f14 = 0x18;
    c.f18 = 0x20;
    c.f1c = 0x18;
    c.f20 = 0;
    c.f22 = 0;
    c.f24 = 0x2c;
    c.f26 = 0xffff;
    c.f28 = 0xffff;
    c.f2c = 0;
    o->b31 = sub_0204f510(&c);
    sub_02051724(o->b31, 2, 2, 0x16, 2, sub_0203deb4(0x164), 0, 2, 0x80);
}
