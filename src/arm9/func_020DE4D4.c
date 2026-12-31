#include "types.h"
#include "arm9_cb.h"

extern s32 sub_020a7e4c(s32, u8 *, s32);
extern u8 g_arm9_0212F904[];
extern u8 g_arm9_0212F90C[];

s32 func_arm9_020DE4D4(s32 h, s32 *p)
{
    s32 a = sub_020a7e4c(h, g_arm9_0212F904, -1);
    s32 b = sub_020a7e4c(h, g_arm9_0212F90C, -1);
    s32 d;
    if (p == 0) {
        return -1;
    }
    if (a == -1 || b == -1) {
        return -1;
    }
    if (p[1] != a) {
        return -1;
    }
    d = p[2] - b;
    if (d < 0) {
        d *= -1;
    }
    if (d > 0x7fffff) {
        d = 0x7fffff;
    }
    return 0x7fffff - d;
}
