#include "types.h"
#include "arm9_ha.h"

extern u8 g_arm9_021F7C24[];

u8 func_arm9_020CB970(void)
{
    return g_arm9_021F7C24[0] == 0x80;
}
