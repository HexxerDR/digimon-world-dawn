#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0217EB0C[];

void func_arm9_020719DC(s16 param_1, u16 param_2)
{
    u8 *p = g_arm9_0217EB0C + param_1 * 0x68;

    if ((p[1] & 1) != 0) {
        p[1] = p[1] | 2;
        *(u16 *)(p + 6) = param_2;
    }
}
