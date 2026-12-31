#include "types.h"
#include "arm9_j.h"

s32 func_arm9_02049800(s32);
void sub_020641b4(s32, s32, s32);

void func_arm9_02040324(s32 a)
{
    u16 x;
    s32 y;
    s32 z;
    x = (u16)func_arm9_02049800(a);
    y = func_arm9_02049800(a);
    z = func_arm9_02049800(a);
    sub_020641b4(x, y, z);
}
