#include "types.h"

// Thumb; swaps the two bytes of a halfword.
u16 func_ov03_02227EC4(u16 x)
{
    u32 hi = (x >> 8) & 0xff;
    u32 lo = (x << 8) & 0xff00;
    return (u16)(hi | lo);
}
