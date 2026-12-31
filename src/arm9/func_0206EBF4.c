#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0217ECDC[];

void func_arm9_0206EBF4(s16 param_1, u16 param_2)
{
    u8 *p = g_arm9_0217ECDC + param_1 * 0x98;

    if ((p[1] & 1) != 0) {
        p[1] = p[1] | 2;
        *(u16 *)(p + 6) = param_2;
    }
}
