#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0216CF5C[];

void func_arm9_02058898(u8 p0, u8 p1, u8 p2, u32 p3)
{
    g_arm9_0216CF5C[1] = p0;
    g_arm9_0216CF5C[3] = p1;
    g_arm9_0216CF5C[0] = p2;
    *(u32 *)(g_arm9_0216CF5C + 8) = p3;
}
