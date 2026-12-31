#include "types.h"
#include "arm9_j.h"

s32 func_02203EA0(void);
void func_arm9_0203EC50(s32);

void func_arm9_02040D08(s32 param_1)
{
    s32 iVar1;

    iVar1 = func_02203EA0();
    if (iVar1 != 0) {
        return;
    }
    *(s32 *)(param_1 + 0x18) = *(s32 *)(param_1 + 0x18) + -2;
    func_arm9_0203EC50(param_1);
}
