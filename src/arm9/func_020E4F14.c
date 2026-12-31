#include "types.h"
#include "arm9_aa.h"

typedef struct {
    u16 f0; u16 pad2; s32 f4; s32 f8; s8 fc; u8 padd[3];
    s32 f10; s32 f14; s32 f18; s32 f1c;
    u16 f20; u16 f22; u16 f24; u16 f26; u16 f28; u16 pad2a; s32 f2c;
} Cfg020E4F14;

typedef struct {
    u8 pad0[0x38];
    s8 b38;
    u8 b39;
    s8 b3a;
    u8 pad3b;
    s32 w3c;
    u8 pad40[0xc];
    s32 w4c;
} Obj20E4F14;

extern s8 sub_0204e95c(s32, s32, s8);
extern u8 sub_0204f510(Cfg020E4F14 *);
extern void *sub_0204fbdc(u8);
extern s32 sub_0203deb4(u16);
extern s32 sub_0207aaa8(u16, s16, s16, u16, u16);
extern void sub_0207c078(s32, s16, s8);
extern void sub_0207d298(s32, u16);
extern void sub_0207d358(s32, u16);

void func_arm9_020E4F14(Obj20E4F14 *o)
{
    Cfg020E4F14 c;
    s32 t;
    s32 k;

    o->b38 = sub_0204e95c(0x65, -1, 9);
    c.f0 = 1;
    c.f4 = 0;
    k = 1;
    if (o->b3a != 0) {
        k = 0x13;
    }
    c.f8 = (s16)k;
    c.fc = o->b38;
    c.f10 = 0;
    c.f14 = 8;
    c.f18 = 0x20;
    c.f1c = 4;
    c.f20 = 0;
    c.f22 = 0;
    c.f24 = 0x38;
    c.f26 = 0xffff;
    c.f28 = 0xffff;
    c.f2c = 0;
    o->b39 = sub_0204f510(&c);
    sub_0204fbdc(o->b39);
    sub_02051724(o->b39, 2, 1, 0x1c, 2, sub_0203deb4(0x183), 0, 0, 0x84);
    t = sub_0207aaa8(0x21f, 0x100, o->b3a == 0 ? 0xc0 : 0x28, 3, 0);
    o->w3c = t;
    sub_0207c078(o->w3c, 0, -1);
    sub_0207d298(o->w3c, 0);
    sub_0207d358(o->w3c, 3);
    o->w4c = -1;
}
