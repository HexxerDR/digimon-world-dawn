#include "types.h"
#include "arm9_ha.h"

void *sub_020e6da8(void);
s32 sub_020ccba0(s32);

s32 func_arm9_020E6E14(void)
{
    u8 *p = sub_020e6da8();

    if (p == NULL) {
        return 0;
    }
    if (*(s32 *)(p + 0x20) == 1) {
        return 0;
    }
    if (sub_020ccba0(1) != 1) {
        return 1;
    }
    return 0;
}
