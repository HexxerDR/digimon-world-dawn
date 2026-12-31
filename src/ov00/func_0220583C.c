#include "types.h"
#include "ov00_t.h"

typedef struct { s32 pad[2]; s32 map; s32 pad2[9]; u32 *dim; } Grid;
extern Grid D_02217614;

void func_ov00_0220583C(s32 *r)
{
    s32 y;
    u32 *d;
    s32 x0;
    s32 x1;
    s32 y1;
    s32 y0;
    s32 w;
    u32 h;
    if (D_02217614.map == 0) {
        return;
    }
    d = D_02217614.dim;
    w = d[0] & 0xffff;
    x0 = r[0] - r[2];
    x1 = r[0] + r[2];
    y0 = r[1] - r[3];
    y1 = r[1] + r[3];
    if (x0 < 0) {
        x0 = 0;
    }
    h = d[1];
    if (y0 < 0) {
        y0 = 0;
    }
    if (x1 >= w) {
        x1 = w - 1;
    }
    if (y1 >= h) {
        y1 = (s16)(h - 1);
    }
    if (x0 >= x1) {
        return;
    }
    do {
        s32 m = 1 << (x0 & 7);
        for (y = y0; y < y1; y++) {
            u8 *q = (u8 *)(D_02217614.map + ((x0 + y * w) >> 3));
            q[8] = q[8] | m;
        }
        x0++;
    } while (x0 < x1);
}
