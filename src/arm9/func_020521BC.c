#include "types.h"

void func_arm9_020521BC(u16 *src, u16 *dst, s32 k, s32 n)
{
    s32 i;
    s32 cnt = n << 4;

    for (i = 0; i < cnt; i++) {
        u16 s = src[i];
        u32 a = s & 0xf;
        u32 b;
        u32 c;
        u32 d;

        if (a != k) {
            dst[i] = a | (dst[i] & 0xfff0);
        }
        b = s & 0xf0;
        if (b != (k << 4)) {
            dst[i] = b | (dst[i] & 0xff0f);
        }
        c = s & 0xf00;
        if (c != (k << 8)) {
            dst[i] = c | (dst[i] & 0xf0ff);
        }
        d = s & 0xf000;
        if (d != (k << 12)) {
            dst[i] = d | (dst[i] & 0x0fff);
        }
    }
}
