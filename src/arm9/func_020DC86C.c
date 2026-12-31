#include "types.h"
#include "arm9_cb.h"

extern void sub_02096f84(u8 *, s32);

s32 func_arm9_020DC86C(u8 *p, s32 k)
{
    if (sub_020dc860(p) == 1 && k == 0) {
        sub_02096a8c(p);
        return 0;
    }
    sub_02096f84(p, 0x41335645);
    sub_02096a8c(p);
    sub_02007528(p + 0x40, 0, 0xc0);
    sub_02007528(p + 0x100, 0, 0x100);
    p[0x200] = 0;
    sub_02007528(p + 0x201, 0, 0xf);
    return 1;
}
