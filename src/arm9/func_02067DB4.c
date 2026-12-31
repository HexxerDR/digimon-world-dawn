#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0217EAAC[];

s32 func_arm9_02067DB4(u8 x)
{
    s32 i;
    u8 *p;
    p = g_arm9_0217EAAC;
    for (i = 0; i < 8; i++) {
        if (p[0] & 1) {
            if (p[1] == x) {
                return 0;
            }
        }
        p += 0xc;
    }
    return 1;
}
