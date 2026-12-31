#include "types.h"
#include "arm9_j.h"

s32 func_arm9_02049800(s32 p);

void func_arm9_0203F034(s32 param_1)
{
    s32 iVar2;
    s32 sVar1;

    iVar2 = func_arm9_02049800(param_1);
    sVar1 = func_arm9_02049800(param_1);
    *(s16 *)((u8 *)param_1 + iVar2 * 2 + 0x5c) = *(s16 *)((u8 *)param_1 + iVar2 * 2 + 0x5c) - sVar1;
}
