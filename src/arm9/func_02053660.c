#include "types.h"
extern u16 *sub_0204a05c(u32);
extern void sub_02007478(s32, void *, s32);
extern void sub_0204a084(s32, s16, s32, s32);

void func_arm9_02053660(s16 a, s32 b, u16 *src) {
    u16 *buf;
    s32 n;
    s32 sz;
    s32 j;
    s32 i;
    s32 d;
    s32 lim;
    n = b + 1;
    sz = n << 6;
    buf = sub_0204a05c(sz);
    sub_02007478(0, buf, sz);
    lim = b << 4;
    i = 0;
    if (lim > 0) {
    d = i;
    do {
        for (j = 0; j < 0x20; j++) {
            buf[d + j] = src[i + j];
        }
        d += 0x40;
        i += 0x20;
    } while (i < lim);
    }
    sub_0204a084(4, a, (n / 2) << 2, (s32)buf);
}










