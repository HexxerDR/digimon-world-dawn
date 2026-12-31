#include "types.h"
#include "arm9_j.h"

extern u8 data_0218EA0C[];

s32 func_arm9_020807E4(void)
{
    u8 *p = (u8 *)&data_0218EA0C;
    return *(s32 *)(p + 0xc);
}
