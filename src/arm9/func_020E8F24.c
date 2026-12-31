#include "types.h"
#include "arm9_ha.h"

s32 func_arm9_02082478_s32(s32);
extern s32 g_arm9_021FA8E4[];

s32 func_arm9_020E8F24(void)
{
    s32 v = g_arm9_021FA8E4[0];
    if (v != 0) {
        return func_arm9_02082478_s32(v);
    }
    return 0;
}
