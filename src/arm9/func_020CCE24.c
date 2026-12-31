#include "types.h"
#include "arm9_ha.h"

extern s16 g_arm9_0212CE8C[];

s32 func_arm9_020CCE24(s32 i)
{
    if (i < 0 || i >= 10) {
        return 8;
    }
    return g_arm9_0212CE8C[i];
}
