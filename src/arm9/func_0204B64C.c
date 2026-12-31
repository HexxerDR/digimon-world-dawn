#include "types.h"
#include "arm9_j.h"

/* Two separate arrays: a literal per symbol (docs/RECIPES.md). */
extern u16 g_arm9_0214C368[];
extern u16 g_arm9_0214C36A[];

void func_arm9_0204B64C(s32 p0, s16 p1, s16 p2)
{
    g_arm9_0214C368[p0 * 2] = p1;
    g_arm9_0214C36A[p0 * 2] = p2;
}
