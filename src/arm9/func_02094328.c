#include "types.h"

extern void sub_0200748C(s32 a, s32 b, s32 c);

void func_arm9_02094328(u8 a, u8 *p, s32 c, u8 *base) {
    u8 *s;
    u8 *q;
    u16 w;
    u8 v;
    s = base + 0xbf0;
    q = base + 0x46c;
    q[1] = a;
    w = *(u16 *)(p + 2);
    if ((w & 2) != 0) {
        v = (u8)(w >> 2);
    } else {
        v = (u8)((w >> 2) + 0x19);
    }
    q[2] = v;
    q[3] = (u8)((q[3] & ~0x7f) | (c & 0x7f));
    sub_0200748C((s32)p, (s32)s, 0xc0);
}
