#include "types.h"
#include "arm9_ha.h"

extern s32 g_arm9_021F8160;

s32 func_arm9_020D49C8(void)
{
    if (g_arm9_021F8160 != 0) {
        return func_arm9_02082478(g_arm9_021F8160);
    }
    return 0;
}
