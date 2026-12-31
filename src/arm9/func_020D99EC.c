#include "types.h"
#include "arm9_cb.h"

u32 func_arm9_020D99EC(void)
{
    u32 r = 0;
    if (sub_020dc0d4(4) == 1) {
        r |= 1;
    }
    if (sub_020dc0d4(0xc) == 1) {
        r |= 2;
    }
    if (sub_020dc0d4(0xb) == 1) {
        r |= 1;
    }
    return r;
}
