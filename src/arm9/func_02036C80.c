#include "types.h"
#include "arm9_j.h"

extern u8 g_0213D900[];

s32 func_arm9_02036C80(void)
{
    return *(s32 *)(g_0213D900 + 0x10) != 0;
}
