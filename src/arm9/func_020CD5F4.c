#include "types.h"
#include "arm9_ha.h"

s32 func_arm9_020CD5F4(s32 *p)
{
    s32 i;

    if (p == NULL || *p == 0) {
        return 0;
    }
    i = 0;
    do {
        if (p[i + 0x14] == 0) {
            break;
        }
        i++;
    } while (i < 8);
    return i;
}
