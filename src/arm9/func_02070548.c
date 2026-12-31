#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0217EBE0[];

void func_arm9_02070548(s16 param_1, u16 param_2)
{
    u8 *p = g_arm9_0217EBE0 + param_1 * 0x7c;

    if ((p[1] & 1) != 0) {
        p[1] = p[1] | 2;
        *(u16 *)(p + 10) = param_2;
    }
}
