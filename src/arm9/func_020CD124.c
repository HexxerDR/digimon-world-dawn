#include "types.h"
#include "arm9_ha.h"

extern u8 g_arm9_021357C8[];

s32 func_arm9_020CD124(void)
{
    s32 i;
    u8 *p;

    for (i = 0, p = g_arm9_021357C8; i < 4 && *(s32 *)(p + 0x3a34) != 0; p += 0x78, i++) {
    }
    return i;
}
