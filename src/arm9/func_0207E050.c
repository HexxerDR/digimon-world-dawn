#include "types.h"

void func_arm9_0207E050(u16 *pal, s32 start, s32 end, s32 sub) {
    s16 pr = sub & 0x1f;
    s16 pg = (sub & 0x3e0) >> 5;
    s16 pb = (sub & 0x7c00) >> 10;
    s32 i;

    for (i = start; i <= end; i++) {
        u16 c = pal[i];
        u16 r = c & 0x1f;
        u16 g = (c & 0x3e0) >> 5;
        u16 b = (c & 0x7c00) >> 10;

        r -= pr;
        g -= pg;
        b -= pb;
        if (r < -1) {
            r = 0;
        }
        if (g < -1) {
            g = 0;
        }
        if (b < -1) {
            b = 0;
        }
        pal[i] = r | (g << 5) | (b << 10);
    }
}