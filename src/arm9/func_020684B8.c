#include "types.h"
#include "arm9_d.h"

void func_arm9_020684B8(u16 *buf, u16 v, s32 pct, s32 w, s16 h)
{
    u16 c;
    s32 n;
    u16 b;
    s32 a;
    s32 i;
    s32 k;

    if (h % 2 != 0) {
        b = h / 2;
        c = b;
        a = b;
    } else {
        a = (u16)(h / 2 - 1);
        b = h / 2;
        c = a + 1;
    }
    if (pct > 100) {
        pct = 100;
    }
    if (pct < 0) {
        pct = 0;
    }
    n = pct * h / 100 / 2;
    if (n <= 0) {
        n = 1;
    }
    for (i = 0; i < n; i++) {
        for (k = 0; k < w; k++) {
            buf[k + w * (a - i)] = buf[k + w * (a - i - (h / 2 - n))];
            buf[k + w * (c + i)] = buf[k + w * (c + i + (h / 2 - n))];
        }
    }
    for (i = n; i < b; i++) {
        for (k = 0; k < w; k++) {
            buf[k + w * (a - i)] = v;
            buf[k + w * (c + i)] = v;
        }
    }
    if (b - n > 0) {
        for (k = 0; k < w; k++) {
            buf[k] = v;
            buf[k + (h - 1) * w] = v;
        }
    }
}
