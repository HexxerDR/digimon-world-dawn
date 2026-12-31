#include "types.h"
#include "arm9_j.h"

extern u8 g_02100A58[];

s32 func_arm9_0202BDAC(s32 x, u8 *p)
{
    u16 a;
    u16 b;
    a = *(u16 *)(p + (x / 16) * 2);
    b = *(u16 *)(g_02100A58 + (x % 16) * 2);
    return (a & b) != 0;
}
