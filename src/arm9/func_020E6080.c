#include "types.h"
#include "arm9_ha.h"

s32 sub_020e5f94(void);

s32 func_arm9_020E6080(void)
{
    s32 *p = (s32 *)sub_020e5f94();
    return p[7] == 0x28;
}
