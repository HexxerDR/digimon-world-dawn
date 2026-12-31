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
} Cfg020D7804;

typedef struct {
    u8 pad0[0x48];
    s32 w48;
    u8 b4c;
    u8 b4d;
} O020D7804;

extern u8 g_arm9_0212ECD0[];
extern void sub_020d78f4(void *);
extern s32 sub_020cf314(void *, s32, s32, s32);
extern s32 sub_0204f510(Cfg020D7804 *);

void func_arm9_020D7804(O020D7804 *o)
{
    Cfg020D7804 b;
    Cfg020D7804 a;

    sub_020d78f4(o);
    o->w48 = sub_020cf314(g_arm9_0212ECD0, 4, 0, 1);
    b.f0 = 5;
    b.f4 = 5;
    b.f8 = 8;
    b.fc = 0;
    b.f10 = 5;
    b.f14 = 8;
    b.f18 = 0x1c;
    b.f1c = 8;
    b.f20 = 0;
    b.f22 = 0;
    b.f24 = 0x88;
    b.f26 = 0xffff;
    b.f28 = 0xffff;
    b.f2c = 0;
    o->b4c = sub_0204f510(&b);
    a.f0 = 5;
    a.f4 = 0;
    a.f8 = 1;
    a.fc = 0;
    a.f10 = 0;
    a.f14 = 1;
    a.f18 = 0x20;
    a.f1c = 4;
    a.f20 = 0;
    a.f22 = 0;
    a.f24 = 0x80;
    a.f26 = 0xffff;
    a.f28 = 0xffff;
    a.f2c = 0;
    o->b4d = sub_0204f510(&a);
}
