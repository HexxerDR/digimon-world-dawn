#include "types.h"
#include "arm9_j.h"

extern u16 *sub_0204FBDC(s32);

void func_arm9_0204FC2C(s32 a, u16 b, u16 c, u16 d, s32 e)
{
    u16 *p;
    p = sub_0204FBDC(a);
    p[0xb] = b;
    p[0xc] = c;
    p[0xd] = d;
    p[0xe] = e;
    *p = *p | 0xc200;
}
