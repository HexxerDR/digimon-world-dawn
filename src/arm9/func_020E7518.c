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
} CfgE7518;

extern s32 sub_0204e95c(s32, s32, s8);
extern s32 sub_0204f510(CfgE7518 *);

void func_arm9_020E7518(s8 *o)
{
    CfgE7518 c;
    o[0x3c] = sub_0204e95c(100, -1, 7);
    c.f0 = 1;
    c.f4 = 0;
    c.f8 = -1;
    c.fc = o[0x3c];
    c.f10 = 0;
    c.f14 = 7;
    c.f18 = 0x20;
    c.f1c = 5;
    c.f20 = 0;
    c.f22 = 0;
    c.f24 = 0x3c;
    c.f26 = 0xffff;
    c.f28 = 0xffff;
    c.f2c = 0;
    o[0x3d] = sub_0204f510(&c);
}
