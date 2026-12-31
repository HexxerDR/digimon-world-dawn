#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0214AFF8[];

s32 func_arm9_0203E5B4(s32 i)
{
    s32 *t = *(s32 **)(g_arm9_0214AFF8 + 0x1c);
    return t[i];
}
