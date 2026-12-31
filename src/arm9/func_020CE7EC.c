#include "types.h"
#include "arm9_ha.h"

extern u8 g_arm9_0212D508[];
s16 *sub_0204a05c(u32);
void sub_0207dcd0(u8 *, s32);

s32 func_arm9_020CE7EC(s32 i)
{
    s32 r = (s32)sub_0204a05c(0x868);
    sub_0207dcd0(g_arm9_0212D508, r);
    return r + i * 8;
}
