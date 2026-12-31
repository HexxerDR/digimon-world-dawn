#include "types.h"
#include "arm9_j.h"

s32 func_arm9_02049800(s32);
void sub_020650d0(s32, s32, u8);

void func_arm9_02040D74(s32 a)
{
    u16 x;
    s32 y;
    u8 z;
    x = (u16)func_arm9_02049800(a);
    y = func_arm9_02049800(a);
    z = (u8)func_arm9_02049800(a);
    sub_020650d0(x, y, z);
}
