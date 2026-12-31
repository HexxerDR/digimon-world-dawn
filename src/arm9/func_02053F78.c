#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0216C118[];

s32 func_arm9_02053F78(s32 a, u16 b)
{
    s32 i;
    u8 *p;
    p = g_arm9_0216C118;
    for (i = 0; i < 3; i++) {
        if (*(s32 *)p == 0) {
            *(s32 *)p = a;
            *(u16 *)(p + 4) = b;
            return 1;
        }
        p += 8;
    }
    return 0;
}
