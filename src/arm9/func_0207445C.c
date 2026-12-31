#include "types.h"
#include "arm9_j.h"

extern s32 g_arm9_0217EA3C[];
extern u16 g_arm9_0217EA2C[];
extern u16 g_arm9_0217EA1C[];

void func_arm9_0207445C(s32 idx, s32 a, u16 b, u16 c)
{
    g_arm9_0217EA3C[idx] = a;
    g_arm9_0217EA2C[idx] = b;
    g_arm9_0217EA1C[idx] = c;
}
