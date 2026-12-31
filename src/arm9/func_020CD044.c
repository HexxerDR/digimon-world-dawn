#include "types.h"
#include "arm9_ha.h"

extern u8 g_arm9_0212CF0E[];

s16 func_arm9_020CD044(s32 i)
{
    return *(s16 *)(g_arm9_0212CF0E + i * 0x5c);
}
