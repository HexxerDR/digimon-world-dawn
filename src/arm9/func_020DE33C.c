#include "types.h"

extern u8 *g_arm9_021FA884;

void func_arm9_020DE33C(s32 a, s32 b)
{
    u8 *v;

    if (a != 0) {
        return;
    }
    v = g_arm9_021FA884;
    *(u16 *)(v + 4) |= 4;
    if (b == 0) {
        return;
    }
    {
        u8 *w = *(u8 **)(g_arm9_021FA884 + 0x1228);
        w[0x200] = 1;
    }
}
