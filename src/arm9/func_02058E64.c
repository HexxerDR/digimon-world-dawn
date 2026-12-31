#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0216CF6C[];

u8 *func_arm9_02058E64(s32 x)
{
    s32 i;
    u8 *p;
    p = g_arm9_0216CF6C;
    for (i = 0; i < 0x100; i++) {
        if (*(s32 *)p & 1) {
            if (*(s32 *)(p + 0xc) == x) {
                return p;
            }
        }
        p += 0x2c;
    }
    return 0;
}
