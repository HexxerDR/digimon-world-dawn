#include "types.h"
#include "arm9_j.h"

extern u8 g_021357C8[];

s32 func_arm9_02032AA4(s32 h)
{
    s32 i;
    u8 *p;
    if (h == 0) {
        return -1;
    }
    p = g_021357C8;
    for (i = 0; i < 0x28; i++) {
        if (h == *(s32 *)(p + 0x288)) {
            return i;
        }
        p += 0x164;
    }
    return -1;
}
