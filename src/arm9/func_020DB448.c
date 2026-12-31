#include "types.h"
#include "arm9_ha.h"

extern u8 g_arm9_021F81E0[];

u16 func_arm9_020DB448(void)
{
    return *(u16 *)(g_arm9_021F81E0 + 6);
}
