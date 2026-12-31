#include "types.h"
#include "arm9_j.h"

extern u32 g_arm9_02170ED8[];

u32 func_arm9_02082478(s32 a);

void func_arm9_0205D338(void)
{
    s32 iVar1;

    iVar1 = func_arm9_02082478(g_arm9_02170ED8[0]);
    if (iVar1 != 0) {
        *(u32 *)(iVar1 + 0x54) = *(u32 *)(iVar1 + 0x54) | 1;
    }
}
