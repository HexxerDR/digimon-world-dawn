#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0216CF6C[];

void func_arm9_02058B74(void)
{
    s32 i;
    u32 *p = (u32 *)g_arm9_0216CF6C;

    for (i = 0; i < 0x100; i++) {
        p[0] = 0;
        p[1] = i;
        p += 11;
    }
}
