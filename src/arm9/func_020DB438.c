#include "types.h"
#include "arm9_ha.h"

extern u8 g_arm9_021F81E0[];

void func_arm9_020DB438(s32 v)
{
    *(s32 *)(g_arm9_021F81E0 + 0xa8) = v;
}
