#include "types.h"
#include "arm9_j.h"
extern u32 g_arm9_0211D260[];
void func_arm9_02019FCC(s32 a, s32 b)
{
    u32 *v = (u32 *)g_arm9_0211D260[2];
    ((void (*)(s32, s32))v[1])(a, b);
}
