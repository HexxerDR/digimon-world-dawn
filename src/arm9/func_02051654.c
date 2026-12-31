#include "types.h"
#include "arm9_j.h"

void sub_02007444(u16 a, s32 b, s32 c);

void func_arm9_02051654(s32 param_1, u32 param_2, s32 param_3)
{
    u32 v = param_2 | param_2 << 4 | param_2 << 8 | param_2 << 12;

    sub_02007444((u16)v, param_1, param_3 << 5);
}
