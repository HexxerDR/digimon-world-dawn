#include "types.h"
#include "arm9_cb.h"

s32 func_arm9_020CBB44(s32 a, s32 b)
{
    s32 r = 8;
    if (a < 0 && b < 0) {
        r = 12;
    } else if (a > 0 && b < 0) {
        r = 9;
    } else if (a > 0 && b > 0) {
        r = 11;
    } else if (a < 0 && b > 0) {
        r = 14;
    }
    return r;
}
