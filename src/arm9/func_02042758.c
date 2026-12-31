#include "types.h"
#include "arm9_j.h"

s32 func_arm9_02049800(s32 p);
void func_arm9_020426c8(s32 a, s32 b);

void func_arm9_02042758(s32 param_1)
{
    s32 a;
    s32 b;

    a = func_arm9_02049800(param_1);
    b = func_arm9_02049800(param_1);
    func_arm9_020426c8(a, b);
}
