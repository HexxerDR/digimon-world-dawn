#include "types.h"
#include "arm9_cb.h"

s32 func_arm9_0206EA90(u32 x)
{
    if (x >= 0x8f && x <= 0xb0) {
        return 0;
    }
    if (x >= 0xb1 && x <= 0xea) {
        return 1;
    }
    if (x >= 0xeb && x <= 0x120) {
        return 2;
    }
    return 6;
}
