#include "types.h"
#include "arm9_j.h"

extern u8 g_0214B048[];

void func_arm9_0203E8EC(s32 p0, u16 p1)
{
    *(u16 *)(g_0214B048 + (p0 + 0x7FF7) * 2) = p1;
}
