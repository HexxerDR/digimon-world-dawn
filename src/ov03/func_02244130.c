#include "types.h"
#include "ov03_h.h"

s32 func_ov03_02244130(u32 c)
{
    if (c <= 0x39) {
        return c - 0x30;
    }
    if (c <= 0x46) {
        return c - 0x37;
    }
    return c - 0x57;
}
