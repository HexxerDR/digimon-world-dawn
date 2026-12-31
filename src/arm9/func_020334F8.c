#include "types.h"
#include "arm9_j.h"

extern s16 g_arm9_02100F24[];

void sub_0207c078(s32 a, s16 b, s32 c);

void func_arm9_020334F8(u32 param_1, s32 param_2)
{
    if (param_1 >= 9) {
        return;
    }
    sub_0207c078(param_2, g_arm9_02100F24[param_1], -1);
}
