#include "types.h"
#include "arm9_j.h"

void sub_020df9c0(u16 a);
void sub_0203e950(u8 a);
void func_arm9_0203EC50(s32);

void func_arm9_020469EC(s32 param_1)
{
    sub_020df9c0(*(u16 *)(param_1 + 2));
    sub_0203e950(*(u16 *)(param_1 + 2) & 0xff);
    func_arm9_0203EC50(param_1);
}
