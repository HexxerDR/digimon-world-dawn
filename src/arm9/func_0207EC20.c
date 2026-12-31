#include "types.h"
#include "arm9_aa.h"

void func_arm9_0207EC20(u16 *src, u16 *dst, s16 x0, s16 y0, u16 w, u16 h)
{
    u16 *d2;
    s32 x1;
    s32 y;
    s32 j;
    s32 x2;
    long i;
    s32 sx;

    x2 = x0 + 0x20;
    d2 = dst + 0x400;
    x1 = (s16)(x0 + 0x20);
    y = y0;
    for (j = y0; j < ((s32)((s16)(y0 + 0x20))); j++, y++) {
        if (y >= h) {
            y = y % h;
        }
        sx = x0;
        for (i = x0; i < x1; i++, sx++) {
            if (sx >= w) {
                sx = sx % w;
            }
            *dst++ = src[y * w + sx];
        }
        sx = x2;
        for (i = x2; i < ((s32)(x1 + 1)); i++, sx++) {
            if (sx >= w) {
                sx = sx % w;
            }
            *d2++ = src[y * w + sx];
        }
        d2 += 0x1f;
    }
}
