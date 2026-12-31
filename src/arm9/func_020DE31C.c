#include "types.h"

extern u8 *g_arm9_021FA884;

void func_arm9_020DE31C(void)
{
    u8 *w = *(u8 **)(g_arm9_021FA884 + 0x1228);
    w[0x200] = 1;
}
