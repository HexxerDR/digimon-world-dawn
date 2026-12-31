#include "types.h"

extern s32 sub_02030b2c(s32);

u16 func_arm9_02034060(s32 *p)
{
    u16 r = 0;
    u16 f;
    if (p == 0) {
        r |= 1;
    }
    f = *(u16 *)((u8 *)p + 0x120);
    if (f & 2) {
        r |= 2;
    }
    if (f & 4) {
        r |= 4;
    }
    if (f & 8) {
        r |= 8;
    }
    if (f & 0x10) {
        r |= 0x10;
    }
    if (sub_02030b2c(*p) >= 0) {
        r |= 0x20;
    }
    return r;
}
