#include "types.h"
#include "arm9_j.h"

extern s16 g_arm9_0214C358[];
extern s16 g_arm9_0214C35A[];

void func_arm9_0204B66C(s32 param_1, s16 *param_2, s16 *param_3)
{
    *param_2 = g_arm9_0214C358[param_1 * 2];
    *param_3 = g_arm9_0214C35A[param_1 * 2];
}
