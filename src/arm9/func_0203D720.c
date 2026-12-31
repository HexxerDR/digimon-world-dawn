#include "types.h"
#include "arm9_j.h"

extern s32 g_arm9_02112998[];

s32 func_arm9_0203D720(s32 i)
{
    return (s32)g_arm9_02112998 + g_arm9_02112998[i];
}
