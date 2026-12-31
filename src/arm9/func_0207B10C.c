#include "types.h"
#include "arm9_j.h"

extern u8 g_02119344[];

s32 func_arm9_0207B10C(s32 p0)
{
    return *(s16 *)(g_02119344 + p0 * 6);
}
