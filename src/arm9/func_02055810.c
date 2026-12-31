#include "types.h"
#include "arm9_j.h"

extern u8 g_0211E440[];

s32 func_arm9_02055810(u8 *p, s32 b)
{
    if (b >= 0x63) {
        return 0;
    }
    if (*(s16 *)(p + 0x52) <= b) {
        return 0;
    }
    return *(s32 *)(g_0211E440 + p[0x1b] * 0x18c + b * 4);
}
