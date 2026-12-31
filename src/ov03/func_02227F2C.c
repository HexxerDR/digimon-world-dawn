#include "types.h"

// Thumb; reverses the byte order of a word (same shape as 0x02227EDC).
u32 func_ov03_02227F2C(u32 x)
{
    u32 a = (x << 24) & 0xff000000;
    u32 b = (x << 8) & 0xff0000;
    u32 c = (x >> 24) & 0xff;
    u32 d = (x >> 8) & 0xff00;
    c = c | d;
    b = b | c;
    a = a | b;
    return a;
}
