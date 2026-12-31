#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0216CF6C[];

void func_arm9_020590F4(s32 param_1, u16 param_2)
{
    u32 *p = (u32 *)(g_arm9_0216CF6C + param_1 * 0x2c);

    *(u16 *)((u8 *)p + 0x2a) = param_2;
    *p = *p | 0x8000000;
}
