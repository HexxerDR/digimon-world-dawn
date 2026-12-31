#include "types.h"
#include "arm9_j.h"

s32 func_arm9_02049800(s32 p);
void sub_020667e4(u16 a, s32 b);

void func_arm9_02040B40(s32 param_1)
{
    u16 uVar1;
    s32 uVar2;

    uVar1 = (u16)func_arm9_02049800(param_1);
    uVar2 = func_arm9_02049800(param_1);
    sub_020667e4(uVar1, uVar2);
}
