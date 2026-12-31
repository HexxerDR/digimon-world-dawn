#include "types.h"
#include "ov06_s.h"

extern s32 sub_0203d86c(s32, s32, u16 *, s32);

s32 func_ov06_022947E8(s32 v, s32 b, u16 *buf)
{
    s32 i;
    s32 a = v;
    s32 r;
    if (v < 0) {
        a = -v;
    }
    r = sub_0203d86c(a, b, buf, 0);
    i = 0;
    while (buf[i] == 0) {
        i++;
    }
    if (v < 0) {
        buf[i - 1] = 0x18;
    }
    return r;
}
