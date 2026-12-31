#include "types.h"

extern u16 *sub_0204d85c(s32);
extern u16 *sub_0204d81c(s32);

void func_arm9_0204C8AC(s32 a, s32 n, s32 add)
{
    u16 *src = sub_0204d85c(a);
    u16 *dst = sub_0204d81c(a);
    s16 i;

    i = 0;
    if (n <= 0) return;
    do {
        u32 c = src[i];
        s16 r = c & 0x1f;
        s16 g = (c & 0x3e0) >> 5;
        s16 b = (c & 0x7c00) >> 10;
        r += add;
        g += add;
        b += add;
        if (r < 0) r = 0;
        if (r > 0x1f) r = 0x1f;
        if (g < 0) g = 0;
        if (g > 0x1f) g = 0x1f;
        if (b < 0) b = 0;
        if (b > 0x1f) b = 0x1f;
        dst[i] = r | ((b << 10) | (g << 5));
        i++;
    } while (i < n);
}

