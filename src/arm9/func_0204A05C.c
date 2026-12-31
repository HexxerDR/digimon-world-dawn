#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0214C320[];

void func_arm9_0204A05C(s32 param_1)
{
    s32 *p = (s32 *)g_arm9_0214C320;

    p[4] = p[4] - (param_1 / 4 + 1) * 4;
}
