#include "types.h"
#include "arm9_j.h"

extern u8 g_02180F84[];

s32 func_arm9_02075108(void)
{
    u8 *p = *(u8 **)(g_02180F84 + 0x18);
    return p != 0 ? p[0x5B] : 1;
}
