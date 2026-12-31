#include "types.h"

extern s32 sub_02030b2c(s32);
extern s32 sub_020cd834(s32, s32);

s32 func_arm9_020EB31C(u8 *a, s32 *b)
{
    s32 r;
    if (b == 0) {
        return -1;
    }
    if (sub_02030b2c(*b) != -1) {
        return 4;
    }
    r = sub_020cd834(*b, *(s32 *)(a + 0x28));
    if (r < 0) {
        r = 5;
    }
    return r;
}
