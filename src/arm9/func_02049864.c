#include "types.h"
#include "arm9_j.h"

u32 func_arm9_02049864(u8 *p0, s32 p1)
{
    u8 *base = *(u8 **)(p0 + 0x18);
    u32 off = p1 * 2;
    u8 *q = base + p1 * 2;
    u32 lo = *(u16 *)(base + off);
    u32 hi = *(u16 *)(q + 2);
    return lo + (hi << 16);
}
