#include "types.h"
#include "arm9_ha.h"

extern s32 g_arm9_021F814C[];

s32 func_arm9_020D3618(void)
{
    if (g_arm9_021F814C[0] == 0) {
        return g_arm9_021F814C[1];
    }
    return -1;
}
