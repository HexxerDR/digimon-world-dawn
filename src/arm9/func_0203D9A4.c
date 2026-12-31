#include "types.h"

extern s32 sub_0203d86c(s32, s32, u16 *, s32);

s32 func_arm9_0203D9A4(s32 a, s32 b, u16 *buf)
{
    s32 i;
    s32 r = sub_0203d86c(a < 0 ? -a : a, b, buf, 0);
    i = 0;
    while (buf[i] == 0) {
        i++;
    }
    if (a > 0) {
        buf[i - 1] = 0x17;
    } else if (a < 0) {
        buf[i - 1] = 0x18;
    }
    return r;
}
