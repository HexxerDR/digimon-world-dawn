#include "types.h"
#include "arm9_j.h"

extern s32 g_arm9_020F3210[];

s32 func_arm9_0203DF2C(s32 i)
{
    return (s32)g_arm9_020F3210 + g_arm9_020F3210[i];
}
