#include "types.h"
#include "arm9_ha.h"

extern u8 g_arm9_0212CEE8[];

s16 func_arm9_020CCFBC(s32 i)
{
    return *(s16 *)(g_arm9_0212CEE8 + i * 0x5c);
}
