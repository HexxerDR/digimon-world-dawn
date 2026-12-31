#include "types.h"
#include "arm9_j.h"

s32 func_arm9_02049800(void);
void func_arm9_0203E960(u8 a, s32 b);
void func_arm9_0203EC50(s32);

void func_arm9_0203EDF8(s32 param_1)
{
    s32 uVar1;

    uVar1 = func_arm9_02049800();
    func_arm9_0203E960(*(u16 *)(param_1 + 2) & 0xff, uVar1);
    func_arm9_0203EC50(param_1);
}
