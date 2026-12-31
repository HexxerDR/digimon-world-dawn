#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0217EA5C[];

s32 func_arm9_02068024(u8 x)
{
    s32 i;
    u8 *p;
    p = g_arm9_0217EA5C;
    for (i = 0; i < 8; i++) {
        if (p[2] & 1) {
            if (p[3] == x) {
                return 0;
            }
        }
        p += 0xa;
    }
    return 1;
}
