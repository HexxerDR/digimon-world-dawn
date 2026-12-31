#include "types.h"
#include "arm9_ha.h"

s32 func_arm9_020CD5A0(s32 *p)
{
    u32 i;
    s32 count;

    if (p == NULL || *p == 0) {
        return 0;
    }
    count = 0;
    i = 1;
    do {
        if (p[10] & (1 << i)) {
            count++;
        }
        i = i + 1;
    } while ((s32)i < 0x11);
    return count;
}
