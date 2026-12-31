#include "types.h"
#include "arm9_j.h"

extern s32 g_arm9_0216C5C4[];

s32 sub_02056bdc(s32 a);

s32 func_arm9_02056C54(s32 param_1)
{
    s32 iVar1;

    iVar1 = g_arm9_0216C5C4[param_1];
    if (iVar1 != -1) {
        return sub_02056bdc(iVar1);
    }
    return 0xffff;
}
