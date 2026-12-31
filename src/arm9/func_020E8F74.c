#include "types.h"
#include "arm9_ha.h"

s32 func_arm9_020E8F74(s32 mask, s32 start)
{
    s32 i = start;

    for (;;) {
        if (i == 7) {
            i = 0;
        } else {
            i = (u16)(i + 1);
        }
        if (mask & (1 << i)) {
            return i;
        }
        if (i == start) {
            return start;
        }
    }
}
