#include "types.h"
#include "arm9_j.h"

u8 *func_arm9_02058E64(void);

void func_arm9_02058FFC(s32 param_1, u16 param_2, u16 param_3)
{
    u32 *puVar1;

    puVar1 = (u32 *)func_arm9_02058E64();
    *(u16 *)((u8 *)puVar1 + 0x10) = param_2;
    *(u16 *)((u8 *)puVar1 + 0x12) = param_3;
    *puVar1 = *puVar1 | 0x1000000;
}
