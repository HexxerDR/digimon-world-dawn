#include "types.h"

extern u8 g_arm9_021F5160[];

u8 *func_arm9_0209CD8C(s32 i)
{
    return &g_arm9_021F5160[i * 8];
}
