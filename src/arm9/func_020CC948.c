#include "types.h"
#include "arm9_ha.h"

BOOL func_arm9_020CC948(s32 a, s32 b)
{
    s32 d = a - b;
    if (d < 0) {
        d = -d;
    }
    return d <= 1;
}
