#include "types.h"
#include "arm9_ha.h"

extern s32 g_arm9_0212EAAC[][2];

s16 *func_arm9_020D05F8(s16 *p)
{
    return p + g_arm9_0212EAAC[*p][0];
}
