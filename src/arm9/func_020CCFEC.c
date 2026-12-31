#include "types.h"
#include "arm9_ha.h"

extern u8 g_arm9_0212CEEC[];

s16 func_arm9_020CCFEC(s32 i)
{
    return *(s16 *)(g_arm9_0212CEEC + i * 0x5c);
}
