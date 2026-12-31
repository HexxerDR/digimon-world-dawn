#include "types.h"
#include "arm9_j.h"

extern u8 g_02100A58[];

void func_arm9_0202BD2C(s32 x, u8 *dst)
{
    u16 *d;
    d = (u16 *)(dst + (x / 16) * 2);
    *d = *d | *(u16 *)(g_02100A58 + (x % 16) * 2);
}
