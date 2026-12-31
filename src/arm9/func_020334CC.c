#include "types.h"
#include "arm9_j.h"

extern s16 g_arm9_02100F24[];

void sub_0207c034(s32 a, s16 b, s32 c);

void func_arm9_020334CC(u32 param_1, s32 param_2)
{
    if (param_1 >= 9) {
        return;
    }
    sub_0207c034(param_2, g_arm9_02100F24[param_1], -1);
}
