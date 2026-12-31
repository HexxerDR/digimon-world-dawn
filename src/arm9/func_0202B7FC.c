#include "types.h"
#include "arm9_j.h"

u32 func_arm9_02082478(s32 a);

void func_arm9_0202B7FC(s32 param_1, s32 param_2)
{
    u8 *iVar1;

    iVar1 = (u8 *)func_arm9_02082478(param_2);
    if (iVar1 == NULL) {
        return;
    }
    *(s16 *)(iVar1 + 0x26) = (s16)param_1;
    *(s16 *)(iVar1 + 0x28) = (s16)param_1;
}
