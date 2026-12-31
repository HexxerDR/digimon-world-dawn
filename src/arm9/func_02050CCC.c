#include "types.h"
#include "arm9_ca.h"

extern char g_arm9_02050F48[];
extern s32 g_arm9_021699E8[];

void func_arm9_02050CCC(u16 a, u16 b)
{
    u8 *p = sub_02082320(g_arm9_02050F48, 0x104);
    *(s32 *)(p + 0x1c) = 0;
    *(s32 *)(p + 0x20) = 0;
    *(u16 *)(p + 0x26) = b;
    *(u16 *)(p + 0x2e) = a;
    g_arm9_021699E8[5] = sub_020824b8(p);
}
