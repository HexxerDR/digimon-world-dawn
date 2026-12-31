#include "types.h"
#include "arm9_j.h"

extern u8 g_0214B048[];

s32 func_arm9_0203E908(s32 p0)
{
    return *(s16 *)(g_0214B048 + (p0 + 0x7FF7) * 2);
}
