#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0213E2A8[];

s32 func_arm9_0203DC4C(s16 a)
{
    return (s32)(g_arm9_0213E2A8 + a * 0x2a);
}
