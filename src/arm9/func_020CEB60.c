#include "types.h"
#include "arm9_ha.h"

extern u8 g_arm9_0212D54C[];

s32 func_arm9_020CEB60(s32 i)
{
    if (i < 0 || i >= 0x30) {
        return -1;
    }
    return *(s16 *)(g_arm9_0212D54C + i * 0x1c + 2);
}
