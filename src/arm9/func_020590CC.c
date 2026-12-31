#include "types.h"
#include "arm9_j.h"

u8 *func_arm9_02058E64(void);

void func_arm9_020590CC(s32 param_1, u16 param_2)
{
    u32 *puVar1;

    puVar1 = (u32 *)func_arm9_02058E64();
    if (puVar1 == NULL) {
        return;
    }
    *(u16 *)((u8 *)puVar1 + 0x2a) = param_2;
    *puVar1 = *puVar1 | 0x8000000;
}
