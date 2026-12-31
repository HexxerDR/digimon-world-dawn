#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0214C320[];

s32 func_arm9_0204BF88(void)
{
    u32 r = func_arm9_02082478(*(u32 *)(g_arm9_0214C320 + 0x14));
    return *(s16 *)((u8 *)r + 0x1E);
}
