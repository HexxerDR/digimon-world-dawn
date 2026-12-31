#include "types.h"
#include "arm9_j.h"

u8 *func_arm9_02058E64(void);

void func_arm9_02059024(s32 param_1, u8 param_2)
{
    u32 *puVar1;

    puVar1 = (u32 *)func_arm9_02058E64();
    if (puVar1 == NULL) {
        return;
    }
    *(u8 *)((u8 *)puVar1 + 0x28) = param_2;
    *puVar1 = *puVar1 | 0x2000000;
}
