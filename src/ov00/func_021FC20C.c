#include "types.h"
#include "ov00_t.h"

s32 func_ov00_021FC20C(u32 a, u8 *p)
{
    if (((a & 1) && p[0x1d] == 0) ||
        ((a & 2) && p[0x1d] == 1) ||
        ((a & 4) && p[0x1d] == 2) ||
        ((a & 8) && p[0x1d] == 3) ||
        ((a & 0x10) && p[0x1d] == 4) ||
        ((a & 0x20) && p[0x1d] == 5) ||
        ((a & 0x40) && p[0x1d] == 6) ||
        ((a & 0x80) && p[0x1d] == 7)) {
        return 1;
    }
    return 0;
}
