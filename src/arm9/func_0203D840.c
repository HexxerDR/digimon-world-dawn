#include "types.h"
#include "arm9_j.h"

u16 *func_arm9_0203D840(u16 *param_1, u16 *param_2)
{
    u32 uVar1 = 0xfffe;
    u32 uVar3 = uVar1 + 1;

    do {
        *param_2++ = *param_1++;
    } while (param_2[-1] != uVar3 && param_2[-1] != uVar1);
    return param_2 - 1;
}
