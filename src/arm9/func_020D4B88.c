#include "types.h"
#include "arm9_d.h"

typedef struct {
    u16 f0; u16 pad2; s32 f4; s32 f8; s8 fc; u8 padd[3];
    s32 f10; s32 f14; s32 f18; s32 f1c;
    u16 f20; u16 f22; u16 f24; u16 f26; u16 f28; u16 pad2a; s32 f2c;
} Cfg020D4B88;

typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
    s32 w20;
    u8 pad24[4];
    s8 b28;
    u8 b29;
    u8 b2a;
    u8 pad2b;
    s32 w2c;
    s16 h30;
    s16 h32;
    s16 h34;
} Obj020D4B88;

extern s8 sub_0204e95c(s32, s32, s8);
extern u8 sub_0204f510(Cfg020D4B88 *);
extern s32 sub_020cf314(void *, s32, s32, s32);
extern void sub_020d532c(Obj020D4B88 *);
extern void sub_020d54bc(Obj020D4B88 *);
extern void sub_020cfe24(s32, s32, s32, s32);
extern u8 g_arm9_0212EB60[];

void func_arm9_020D4B88(Obj020D4B88 *o)
{
    Cfg020D4B88 a;
    Cfg020D4B88 b;

    o->h30 = 0;
    o->h32 = 0;
    o->h34 = 0;
    o->b28 = sub_0204e95c(0x99, -1, 2);
    a.f0 = 3;
    a.f4 = 0xb;
    a.f8 = 0;
    a.fc = o->b28;
    a.f10 = 0xb;
    a.f14 = 0x18;
    a.f18 = 0x15;
    a.f1c = 0x18;
    a.f20 = 0;
    a.f22 = 0;
    a.f24 = 0xffff;
    a.f26 = 0x120;
    a.f28 = 0xffff;
    a.f2c = 0;
    o->b29 = sub_0204f510(&a);
    b.f0 = 3;
    b.f4 = 0x19;
    b.f8 = 0x12;
    b.fc = o->b28;
    b.f10 = 0x19;
    b.f14 = 0x12;
    b.f18 = 9;
    b.f1c = 2;
    b.f20 = 0;
    b.f22 = 0;
    b.f24 = 0xffff;
    b.f26 = 0x12;
    b.f28 = 0xffff;
    b.f2c = 0;
    o->b2a = sub_0204f510(&b);
    o->w2c = sub_020cf314(g_arm9_0212EB60, 0xe, 0, 1);
    o->w20 = 0;
    sub_020d532c(o);
    sub_020d54bc(o);
    sub_020cfe24(o->w2c, 5, 999, 0);
    sub_020cfe24(o->w2c, 6, 999, 0);
    o->w1c = 0;
}
