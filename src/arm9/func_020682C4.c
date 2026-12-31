#include "types.h"
#include "arm9_bb.h"

void func_arm9_020682C4(u16 *buf, u16 fill, s16 pct, s16 w, s16 h)
{
    u16 c;
    u16 e1;
    u16 e2;
    long n;
    s32 i;
    s32 j;

    if (w % 2 != 0) {
        c = e2 = e1 = w / 2;
    } else {
        c = w / 2 - 1;
        e1 = w / 2;
        e2 = c + 1;
    }
    if (pct > 100) pct = 100;
    if (pct < 0) pct = 0;
    n = (pct * w / 100) / 2;
    for (i = 0; i < n; i++) {
        for (j = 0; j < h; j++) {
            buf[c + j * w - i] = buf[c + j * w - i - (w / 2 - n)];
            buf[e2 + j * w + i] = buf[e2 + j * w + i + (w / 2 - n)];
        }
    }
    for (i = n; i < e1; i++) {
        for (j = 0; j < h; j++) {
            buf[c + j * w - i] = fill;
            buf[e2 + j * w + i] = fill;
        }
    }
    if (e1 - n > 0) {
        for (j = 0; j < h; j++) {
            buf[j * w] = fill;
            buf[(j + 1) * w - 1] = fill;
        }
    }
}
