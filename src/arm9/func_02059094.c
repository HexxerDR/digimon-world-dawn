#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0216CF6C[];

void func_arm9_02059094(s32 param_1, u8 param_2)
{
    u32 *p = (u32 *)(g_arm9_0216CF6C + param_1 * 0x2c);

    *(u8 *)((u8 *)p + 0x29) = param_2;
    *p = *p | 0x4000000;
}
