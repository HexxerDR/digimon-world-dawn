#include "types.h"
#include "arm9_ca.h"

extern void sub_02065130(s32, s32, s32);

void func_arm9_02040DB0(s32 a)
{
    u16 x = func_arm9_02049800(a);
    s32 y = func_arm9_02049800(a);
    u8 z = func_arm9_02049800(a);
    if (func_arm9_0202EAFC(0xc1d) != 0) return;
    sub_02065130(x, y, z);
}
