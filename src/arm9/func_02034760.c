#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_02101344[];

s32 func_arm9_02034760(s16 a)
{
    return (s32)(g_arm9_02101344 + a * 0x2c);
}
