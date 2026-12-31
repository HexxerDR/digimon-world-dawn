#include "types.h"
#include "arm9_ha.h"

s32 func_arm9_02082478_s32(s32);
extern s32 g_arm9_021F8188[];

s32 func_arm9_020D8DB8(void)
{
    s32 v = g_arm9_021F8188[1];
    if (v != 0) {
        return func_arm9_02082478_s32(v);
    }
    return 0;
}
