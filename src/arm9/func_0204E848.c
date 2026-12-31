#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_021699E8[];

void func_arm9_0204E848(u8 p0, u8 p1)
{
    g_arm9_021699E8[1] = p0;
    g_arm9_021699E8[3] = p1;
    *(u16 *)(g_arm9_021699E8 + 4) = 0;
}
