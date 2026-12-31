#include "types.h"
#include "arm9_ha.h"

s32 func_arm9_020E8FB0(s32 mask, s32 start)
{
    s32 i = start;

    for (;;) {
        if (i == 0) {
            i = 6;
        } else {
            i = (u16)(i - 1);
        }
        if (mask & (1 << i)) {
            return i;
        }
        if (i == start) {
            return start;
        }
    }
}
