#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0214CF1E[];

s32 sub_0204b84c(void);

s32 func_arm9_0204B8E4(s32 param_1)
{
    s32 iVar1;

    iVar1 = sub_0204b84c();
    return *(s16 *)(g_arm9_0214CF1E + param_1 * 0x82 + iVar1 * 2);
}
