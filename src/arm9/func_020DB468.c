#include "types.h"
#include "arm9_ha.h"

extern u8 g_arm9_021F81E0[];

u32 func_arm9_020DB468(void)
{
    return *(u32 *)(g_arm9_021F81E0 + 0x20);
}
