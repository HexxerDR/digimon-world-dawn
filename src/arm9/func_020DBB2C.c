#include "types.h"
#include "arm9_ha.h"

extern u8 g_arm9_021F8DA0[];
extern u8 g_arm9_021F8380[];
void sub_020124cc(void *, void *, s32);

void func_arm9_020DBB2C(s32 a)
{
    sub_020124cc(g_arm9_021F8DA0, g_arm9_021F8380, a);
}
