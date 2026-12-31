#include "types.h"
#include "arm9_j.h"

s32 func_arm9_02049800(s32 p);
u16 Rand(s32 n);

void func_arm9_02042088(s32 param_1)
{
    s32 idx;
    u16 v;

    idx = func_arm9_02049800(param_1);
    v = Rand(func_arm9_02049800(param_1));
    *(u16 *)((u8 *)param_1 + idx * 2 + 0x5c) = v;
}
