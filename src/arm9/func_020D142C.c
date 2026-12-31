#include "types.h"
#include "arm9_ha.h"

extern s32 g_arm9_021F8144[];

s32 func_arm9_020D142C(void)
{
    if (g_arm9_021F8144[0] != 0) {
        return func_arm9_02082478(g_arm9_021F8144[0]);
    }
    return 0;
}
