#include "types.h"
#include "arm9_ha.h"

extern u8 g_arm9_021F7C24[];
extern char g_arm9_020CB790[];
u8 *sub_02082320(char *, s32);

void func_arm9_020CB754(s32 v)
{
    u8 *p;

    *(u16 *)(g_arm9_021F7C24 + 2) = v;
    p = sub_02082320(g_arm9_020CB790, 0x119);
    *(s32 *)(p + 0x1c) = 0;
    *(s32 *)(p + 0x20) = 0;
    p[0x64] = 0xff;
}
