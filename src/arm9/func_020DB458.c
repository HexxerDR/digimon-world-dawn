#include "types.h"
#include "arm9_j.h"

extern u8 g_021F81E0[];

u32 func_arm9_020DB458(void)
{
    return *(u32 *)(g_021F81E0 + 0x10);
}
