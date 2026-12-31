#include "types.h"
#include "arm9_ha.h"

s32 func_arm9_020CC924(s32 a, s32 b)
{
    s32 h;
    s32 d;
    h = (s16)((a + b) / 2);
    d = h - b;
    if (d < 0) {
        d = -d;
    }
    if (d <= 1) {
        h = b;
    }
    return h;
}
