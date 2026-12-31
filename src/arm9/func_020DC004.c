#include "types.h"
#include "arm9_ha.h"

extern u8 g_arm9_021FA820[];

u32 func_arm9_020DC004(void)
{
    return **(u32 **)(g_arm9_021FA820 + 4);
}
