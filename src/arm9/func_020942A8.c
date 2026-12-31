#include "types.h"

extern void sub_0200748C(s32 a, s32 b, s32 c);

void func_arm9_020942A8(s32 idx, u8 *p, s32 c, u8 *base) {
    u8 *s;
    u8 *e;
    u16 w;
    s32 v;
    s = base + 0x470 + idx * 0xc0;
    e = base + 0x444 + idx * 4;
    w = *(u16 *)(p + 2);
    if ((w & 2) != 0) {
        v = (w >> 2) & 0xff;
    } else {
        v = ((w >> 2) + 0x19) & 0xff;
    }
    if ((u8)v > e[2]) {
        e[2] = v;
        e[3] = (u8)((e[3] & ~0x7f) | (c & 0x7f));
    }
    sub_0200748C((s32)p, (s32)s, 0xc0);
}

