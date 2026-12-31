#include "types.h"

typedef struct Hc1Obj {
    u8 p0[0xc0];
    u8 c0;
    u8 p1[3];
    u16 c4;
    u8 p2[0x4a];
    u32 f110;
    u8 p3[0x28];
    s32 (*fnA)(s32, s32 *, s32 *, s32);
    s32 f140;
    s32 f144;
    s32 f148;
    u8 p4[0x10];
    s32 f15c;
    s32 (*fn160)(struct Hc1Obj *, s32);
    void (*fn164)(struct Hc1Obj *);
} Hc1Obj;

s32 *sub_020c3dfc(s32);
void sub_020c5774(Hc1Obj *, s32);

void func_arm9_020C608C(Hc1Obj *a)
{
    u8 old;
    Hc1Obj *o;
    s32 *q;
    u16 c4;
    s32 loc[4];
    u32 prod;


    o = a;
    loc[0] = o->f148;
    loc[1] = o->f144;
    loc[2] = o->f144;
    loc[3] = 0;
    if (o->fnA(0, loc, &loc[2], o->f140) == 0) {
        return;
    }
    q = sub_020c3dfc(loc[2]);
    if (q == 0) {
        return;
    }
    old = o->c0;
    c4 = o->c4;
    o->fn164(o);
    sub_020c5774(o, *q);
    if (o->fn160(o, *q) == 0) {
        return;
    }
    if (c4 != o->c4) {
        return;
    }
    if (old == 0) {
        if (o->c0 != 0) {
            return;
        }
    }
    if (old != 0) {
        if (o->c0 == 0) {
            return;
        }
    }
    o->f144 = loc[2];
    prod = (u32)o->c4 * (u32)loc[3];
    o->f15c = (s32)(prod / 1000);
    if (o->f15c != 0 && o->c0 == 2) {
        o->f110 = o->f110 | 0x10;
    } else {
        o->f110 = o->f110 & ~0x10;
    }
    o->f110 = o->f110 & ~0x20;
}
