#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_0214AFF8[];

void func_arm9_02045F18(u8 *o)
{
    u16 v = *(u16 *)(*(u8 **)(o + 0x18) + 4);
    if (func_arm9_0202EAFC(v & 0x7fff) == (s32)((u32)v << 1) >> 16) {
        u16 *q = *(u16 **)(o + 0x18);
        *(u32 *)(o + 0x18) = *(s32 *)(g_arm9_0214AFF8 + 0x1c) + (q[0] + (q[1] << 16));
    } else {
        *(s32 *)(o + 0x18) = *(s32 *)(o + 0x18) + 6;
    }
}
