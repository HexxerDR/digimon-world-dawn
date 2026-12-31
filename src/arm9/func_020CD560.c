#include "types.h"
#include "arm9_ha.h"

void func_arm9_020CD560(s32 *p, s32 v)
{
    if (p == 0 || *p == 0) {
        return;
    }
    if (v < 0 || v >= 0x11) {
        return;
    }
    *(u8 *)((u8 *)p + 0x1c) = (u8)v;
}
