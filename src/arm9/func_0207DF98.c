#include "types.h"

void func_arm9_0207DF98(u16 *pal, s32 start, s32 end, u16 col) {
    u16 pr = col & 0x1f;
    u16 pg = (col & 0x3e0) >> 5;
    u16 pb = (col & 0x7c00) >> 10;
    s32 i;

    for (i = start; i <= end; i++) {
        u16 c = pal[i];
        u16 r = c & 0x1f;
        u16 g = (c & 0x3e0) >> 5;
        u16 b = (c & 0x7c00) >> 10;

        r += pr;
        g += pg;
        b += pb;
        if (r >= 0x1f) {
            r = 0x1f;
        }
        if (g >= 0x1f) {
            g = 0x1f;
        }
        if (b >= 0x1f) {
            b = 0x1f;
        }
        pal[i] = r | (g << 5) | (b << 10);
    }
}