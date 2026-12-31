#include "types.h"
#include "arm9_cb.h"

extern s32 sub_0204d180(s16, s16, s16, s32, s32);
extern s32 sub_0204d1b0(s16, s16, s16, s32, s32);

s32 func_arm9_020CCC20(s32 f, s32 a, s32 b, s32 c, s32 d)
{
    if (c < b) {
        return -1;
    }
    if (f != 0) {
        return sub_0204d180(b + a * 16, c - b, d, 1, 10000);
    }
    return sub_0204d1b0(b + a * 16, c - b, d, 1, 10000);
}
