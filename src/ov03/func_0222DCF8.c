#include "types.h"

u32 func_0222DD24(u8 *p);

// Clears an 8-byte header, writes the body after it, stores the body length in the header, returns the total length.
u32 func_ov03_0222DCF8(u8 *p)
{
    u32 n;

    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;
    p[4] = 0;
    p[5] = 0;
    p[6] = 0;
    p[7] = 0;
    n = func_0222DD24(p + 8) - (u32)p;
    *(u16 *)p = n - 8;
    return n;
}
