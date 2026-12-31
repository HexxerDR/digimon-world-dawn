#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_021699E8[];

s32 func_arm9_02050C6C(void)
{
    return *(s32 *)(g_arm9_021699E8 + 0x10) != 0;
}
