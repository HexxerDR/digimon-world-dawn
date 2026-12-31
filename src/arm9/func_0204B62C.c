#include "types.h"
#include "arm9_j.h"

/* Two separate arrays: a literal per symbol (docs/RECIPES.md). */
extern u16 g_arm9_0214C358[];
extern u16 g_arm9_0214C35A[];

void func_arm9_0204B62C(s32 p0, s16 p1, s16 p2)
{
    g_arm9_0214C358[p0 * 2] = p1;
    g_arm9_0214C35A[p0 * 2] = p2;
}
