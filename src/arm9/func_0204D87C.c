#include "types.h"
#include "arm9_j.h"

u8 *sub_02082320(void *, s32);
s32 sub_020824b8(void);
extern u8 g_arm9_0204D8BC[];
extern s32 g_arm9_021699E4;

void func_arm9_0204D87C(s32 x)
{
    u8 *p;
    p = sub_02082320(g_arm9_0204D8BC, 0x109);
    g_arm9_021699E4 = sub_020824b8();
    *(s32 *)(p + 0x1c) = 0;
    *(s32 *)(p + 0x20) = x;
}
