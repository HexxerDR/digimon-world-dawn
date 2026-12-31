#include "types.h"
#include "arm9_d.h"

void func_arm9_0205045C(u16 *buf, s32 w, s32 h, u16 fill, s32 pct)
{
    s32 b;
    s32 i;
    s32 j;
    s32 a;
    s32 k;
    s32 t;
    s32 n;

    if (w % 2 != 0) {
        a = (u16)(w / 2 + 1);
        b = a;
    } else {
        a = (u16)(w / 2 - 1);
        b = (u16)(a + 1);
    }
    if (pct > 100) {
        pct = 100;
    }
    if (pct < 0) {
        pct = 0;
    }
    n = pct * w;
    k = (s16)(n / 100 / 2);
    for (i = 0; i < k; i++) {
        for (j = 0; j < h; j++) {
            t = a + j * w - i;
            buf[t] = buf[t - (w / 2 - k)];
            (buf + b)[j * w + i] = (buf + (w / 2 - k) + b)[j * w + i];
        }
    }
    for (i = k; i < w / 2; i++) {
        for (j = 0; j < h; j++) {
            buf[a + j * w - i] = fill;
            buf[j * w + b + i] = fill;
        }
    }
}
