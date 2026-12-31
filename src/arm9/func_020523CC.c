#include "types.h"
#include "arm9_ca.h"

extern u8 *sub_0204f2c8(s32);

u16 func_arm9_020523CC(s32 a, s32 b)
{
    u8 *p = sub_0204f2c8(a);
    if (p != 0) {
        u8 *q = *(u8 **)(p + 0x18);
        u16 w = (u16)(*(u16 *)(q + 4) >> 3);
        u16 h = (u16)(*(u16 *)(q + 6) >> 3);
        return ((u16 *)q)[b * (w * h * 0x10 + 1) + 4];
    }
    return 0;
}
