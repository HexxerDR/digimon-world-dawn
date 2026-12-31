#include "types.h"
#include "arm9_j.h"

extern u16 *sub_0204FBDC(s32);

void func_arm9_0204FBF8(s32 a, u16 b, u16 c)
{
    u16 *p;
    p = sub_0204FBDC(a);
    p[0xb] = b;
    p[0xc] = c;
    p[0xd] = 0;
    p[0xe] = 0;
    *p = *p | 0xc200;
}
