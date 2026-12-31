#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0214CC94[];

s32 sub_0204b898(void);

s32 func_arm9_0204B90C(s32 param_1)
{
    s32 iVar1;

    iVar1 = sub_0204b898();
    return *(s16 *)(g_arm9_0214CC94 + param_1 * 0x82 + iVar1 * 2);
}
