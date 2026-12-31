#include "types.h"
#include "arm9_ca.h"

extern u8 *func_arm9_0204F2C8(s32);

u8 *func_arm9_02052344(s32 a, s32 b)
{
    u8 *p = *(u8 **)(func_arm9_0204F2C8(a) + 0x18);
    u32 w = (u16)(*(u16 *)(p + 4) >> 3);
    u32 h = (u16)(*(u16 *)(p + 6) >> 3);
    return p + (b * (w * h * 0x10 + 1) + 4) * 2;
}
