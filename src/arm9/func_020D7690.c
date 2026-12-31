#include "types.h"
#include "arm9_ha.h"

extern s32 g_arm9_021F8184;

s32 func_arm9_020D7690(void)
{
    if (g_arm9_021F8184 != 0) {
        return func_arm9_02082478(g_arm9_021F8184);
    }
    return 0;
}
