#include "types.h"

extern u8 g_arm9_021F8190[];

s32 func_arm9_020D9854(void)
{
    return *(s32 *)(g_arm9_021F8190 + 4) == 0;
}
