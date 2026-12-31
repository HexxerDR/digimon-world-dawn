#include "types.h"
#include "arm9_j.h"

u32 func_arm9_02049880(u8 *p0)
{
    u16 *p = *(u16 **)(p0 + 0x18);
    u32 r = p[0] + (p[1] << 16);
    *(u16 **)(p0 + 0x18) = p + 2;
    return r;
}
