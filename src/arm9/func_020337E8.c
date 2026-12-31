#include "types.h"
#include "arm9_ca.h"

extern u8 *sub_0207c338(s32);
extern void sub_0207a7f0(u16, s16, s16, u16, u16, s32);
extern u16 g_arm9_02100F36[];

void func_arm9_020337E8(u32 a, s32 b)
{
    u8 *p = sub_0207c338(b);
    if (a >= 9) a = 9;
    sub_0207a7f0(g_arm9_02100F36[a], *(s16 *)(p + 2), *(s16 *)(p + 6), p[0x28], 0, b);
}
