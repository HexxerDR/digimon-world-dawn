#include "types.h"
#include "arm9_ha.h"

extern u8 g_arm9_0212CEEA[];

s16 func_arm9_020CCFD4(s32 i)
{
    return *(s16 *)(g_arm9_0212CEEA + i * 0x5c);
}
