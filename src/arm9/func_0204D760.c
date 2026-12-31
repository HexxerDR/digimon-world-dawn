#include "types.h"
#include "arm9_j.h"

void func_arm9_0204D760(s32 param_1, u8 *param_2)
{
    s32 iVar1;
    s32 iVar2;
    s16 idx = *(s16 *)(param_2 + 8);

    iVar1 = param_1 + 0x2400 + idx * 2;
    iVar2 = param_1 + 0x4800 + idx * 2;
    if (*(s32 *)(param_2 + 0xc) == iVar1) {
        *(s32 *)(param_2 + 0xc) = iVar2;
    } else {
        *(s32 *)(param_2 + 0xc) = iVar1;
    }
}
