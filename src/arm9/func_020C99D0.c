#include "types.h"

extern s32 sub_020c830c(s32, s32, s32);
extern s32 sub_020c9b34(s32 *, s32, s32, s32, s32, s32, s32);

s32 func_arm9_020C99D0(s32 *p, s32 a1, s32 x, s32 a3, s32 a5, s32 a6, s32 a7, s32 a8)
{
    s32 r;

    if ((a7 & 0x100) != 0) {
        r = sub_020c830c(p[1], p[3], a8);
        x += a5 - r;
    } else if ((a7 & 0x80) != 0) {
        r = sub_020c830c(p[1], p[3], a8);
        x += (a5 + 1) / 2 - (r + 1) / 2;
    }
    return sub_020c9b34(p, a1, x, a3, a6, a7, a8);
}
