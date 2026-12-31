#include "types.h"
#include "ov06_v.h"

extern s32 sub_0203e578(s32);
extern void sub_0203ebf8(s32, u8, s16);
extern void sub_0203ebc4(s32);

s32 func_ov06_02294318(s32 x, s32 px, s32 py)
{
    s32 d;
    s32 w;
    s32 h;
    s32 k;
    s32 o11;
    s32 o10;
    s16 v;
    if (x < 0) {
        v = -x;
    } else {
        v = x;
    }
    if (x > 9999) {
        v = 9999;
    }
    if (v > 999) {
        d = 4;
    } else if (v > 99) {
        d = 3;
    } else if (v > 9) {
        d = 2;
    } else {
        d = 1;
    }
    d = d + 1;
    w = d * 11;
    k = 0;
    o11 = 0;
    o10 = 0;
    for (;;) {
        h = sub_0203e578(0xe5);
        sub_0203ebf8(h, 0, px - o11 + w / 2);
        sub_0203ebf8(h, 1, py);
        sub_0203ebf8(h, 2, v % 10);
        sub_0203ebf8(h, 3, o10);
        sub_0203ebf8(h, 4, 0x3c - o10);
        sub_0203ebf8(h, 5, 0x20);
        v = v / 10;
        if (v == 0) {
            break;
        }
        o11 += 11;
        o10 += 10;
        k++;
    }
    h = sub_0203e578(0xe5);
    sub_0203ebf8(h, 0, px - (k + 1) * 11 + w / 2);
    sub_0203ebf8(h, 1, py);
    if (x < 0) {
        sub_0203ebf8(h, 2, 0xb);
    } else {
        sub_0203ebf8(h, 2, 0xa);
    }
    sub_0203ebf8(h, 3, (k + 1) * 10);
    sub_0203ebf8(h, 4, 0x3c - (k + 1) * 10);
    sub_0203ebf8(h, 5, 0x20);
    sub_0203ebc4(h);
    return h;
}
