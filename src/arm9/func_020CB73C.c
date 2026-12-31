#include "types.h"
#include "arm9_ha.h"

extern u8 g_arm9_0211BE44[];

s16 func_arm9_020CB73C(s32 i)
{
    return *(s16 *)(g_arm9_0211BE44 + i * 0x18 + 6);
}
