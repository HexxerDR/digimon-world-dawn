#include "types.h"
#include "arm9_j.h"

extern u32 g_arm9_0214C320[];

u32 func_arm9_02082478(s32 a);

void func_arm9_0204BF38(void)
{
    s32 iVar1;

    iVar1 = func_arm9_02082478(g_arm9_0214C320[5]);
    *(u16 *)(iVar1 + 0x1c) = 2;
    *(u32 *)(iVar1 + 0x38) = 1;
}
