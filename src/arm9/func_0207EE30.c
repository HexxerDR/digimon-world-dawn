#include "types.h"
#include "arm9_j.h"

extern u8 g_0207EDF4[];
extern u8 *sub_02082320(void *, s32);

void func_arm9_0207EE30(s32 p)
{
    u8 *r;
    if (p == 0) {
        return;
    }
    r = sub_02082320(g_0207EDF4, 0x101);
    *(s32 *)(r + 0x10) = 0;
    *(s32 *)(r + 0x1c) = p;
}
