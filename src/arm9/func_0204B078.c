#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_0211E0FA[];
extern u8 g_arm9_0211E0FC[];

s32 func_arm9_0204B078(s32 i, s32 x, s32 y)
{
    s32 r = ((x & 0x1f) + (y & 0x1f) * 0x20) * 2;
    if ((x & 0x3f) > 0x1f) {
        r += *(s16 *)(g_arm9_0211E0FA + i * 8);
    }
    if ((y & 0x3f) > 0x1f) {
        r += *(s16 *)(g_arm9_0211E0FC + i * 8);
    }
    return r;
}
