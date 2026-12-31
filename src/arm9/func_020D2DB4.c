#include "types.h"
#include "arm9_ha.h"

extern u8 g_arm9_0212EB44[];

u8 func_arm9_020D2DB4(s32 i)
{
    if (i < 0 || i >= 9) {
        i = 0;
    }
    return g_arm9_0212EB44[i];
}
