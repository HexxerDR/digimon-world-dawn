#include "types.h"
#include "arm9_j.h"

extern s32 g_arm9_021066B4[];

s32 func_arm9_0203D734(s32 i)
{
    return (s32)g_arm9_021066B4 + g_arm9_021066B4[i];
}
