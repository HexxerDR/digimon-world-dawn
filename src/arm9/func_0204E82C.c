#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_021699E8[];

void func_arm9_0204E82C(u8 p0, u8 p1)
{
    g_arm9_021699E8[2] = p0;
    g_arm9_021699E8[0] = p1;
    *(u16 *)(g_arm9_021699E8 + 4) = 0;
}
