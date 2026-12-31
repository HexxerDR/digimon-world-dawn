#include "types.h"
#include "arm9_ca.h"

extern u32 sub_02034060(void);

s32 func_arm9_0205B2B8(void)
{
    u32 k = sub_02034060();
    if (k != 0) {
        if (k & 0x10) return 2;
        if (k & 0x20) return 3;
        if (k & 8) return 4;
        if (k & 2) return 5;
        if (k & 4) return 5;
    }
    return 0;
}
