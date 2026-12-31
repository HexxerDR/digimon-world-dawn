#include "types.h"
#include "arm9_j.h"

s32 func_arm9_0204D788(u8 *param_1)
{
    s32 iVar1;

    for (iVar1 = 0; iVar1 < 0x10; iVar1++) {
        if (*param_1 == 0) {
            break;
        }
        param_1 = param_1 + 0x18;
    }
    return iVar1;
}
