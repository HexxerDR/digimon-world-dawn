#include "types.h"
#include "arm9_ha.h"

void func_arm9_020CD4E4(s32 *p, s32 v)
{
    if (p == 0 || *p == 0) {
        return;
    }
    if (v < 0 || v >= 9) { return; }
    *(u8 *)((u8 *)p + 0x1d) = (u8)v;
}
