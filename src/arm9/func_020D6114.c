#include "types.h"
#include "arm9_ha.h"

extern s32 g_arm9_021F8180;

s32 func_arm9_020D6114(void)
{
    if (g_arm9_021F8180 != 0) {
        return func_arm9_02082478(g_arm9_021F8180);
    }
    return 0;
}
