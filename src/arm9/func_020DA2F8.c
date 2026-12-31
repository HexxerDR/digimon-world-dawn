#include "types.h"
#include "arm9_ha.h"

extern s32 g_arm9_021F81E0[];

void func_arm9_020DA2F8(s32 v)
{
    if ((u32)(g_arm9_021F81E0[4] - 9) > 1) {
        g_arm9_021F81E0[8] = v;
    }
}
