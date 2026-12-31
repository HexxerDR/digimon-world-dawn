#include "types.h"
#include "arm9_ha.h"

s32 func_arm9_020DF33C(void)
{
    u8 *p;
    p = (u8 *)func_arm9_020DE5A4();
    return *(s32 *)(p + 4) != -1;
}
