#include "types.h"
#include "arm9_j.h"

extern s32 g_arm9_021025FC[];

s32 func_arm9_0203D748(s32 i)
{
    return (s32)g_arm9_021025FC + g_arm9_021025FC[i];
}
