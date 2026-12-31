#include "types.h"

extern s16 *sub_0204a05c(u32);
extern void sub_0204add4(s16, s16, s16, s16, s32, s32, s16 *, s16, u16);

s16 *func_arm9_0204AD28(s16 a, s16 b, s16 c, s16 d, u8 *q)
{
    s16 *buf = sub_0204a05c(c * d * 2 + 4);
    u16 w = *(s16 *)(q + 2) + (*(u16 *)(q + 4) << 12);
    s16 f = 0;

    buf[0] = c;
    buf[1] = d;
    if (*(s16 *)(q + 0x18) > 0x20) {
        f = 1;
    }
    if (*(s16 *)(q + 0x1a) > 0x20) {
        f += 2;
    }
    sub_0204add4(a, b, c, d, *(s16 *)(q + 0x18), *(s32 *)(q + 0x14), buf + 2,
                 f, w);
    return buf;
}
