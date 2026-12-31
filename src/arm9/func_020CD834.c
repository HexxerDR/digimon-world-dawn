#include "types.h"
#include "arm9_cb.h"

s32 func_arm9_020CD834(s32 key, s32 *p)
{
    s32 i, j;
    if (key == 0) {
        return -1;
    }
    i = 0;
    do {
        if (p[0] != 0) {
            j = 0;
            do {
                if (key == p[j + 0x14]) {
                    return i;
                }
                j++;
            } while (j < 8);
        }
        i++;
        p += 0x1e;
    } while (i < 4);
    return -1;
}
