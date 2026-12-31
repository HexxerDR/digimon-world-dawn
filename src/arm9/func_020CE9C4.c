#include "types.h"
#include "arm9_ha.h"

extern u8 g_arm9_0212DA8C[];

s32 func_arm9_020CE9C4(s32 i)
{
    if (i < 0 || i >= 0x56) {
        return -1;
    }
    return *(s16 *)(g_arm9_0212DA8C + i * 0x30 + 4);
}
