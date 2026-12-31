#include "types.h"
#include "arm9_j.h"

extern s16 g_arm9_0214C368[];
extern s16 g_arm9_0214C36A[];

void func_arm9_0204B694(s32 param_1, s16 *param_2, s16 *param_3)
{
    *param_2 = g_arm9_0214C368[param_1 * 2];
    *param_3 = g_arm9_0214C36A[param_1 * 2];
}
