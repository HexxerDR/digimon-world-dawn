#include "types.h"

extern s16 g_arm9_02100B08[];
extern s16 g_arm9_02100D08[];
extern s16 g_arm9_02181208[][4];

void func_arm9_02075928(s32 index, s32 angle)
{
    g_arm9_02181208[index][3] = g_arm9_02100B08[angle];
    g_arm9_02181208[index][0] = g_arm9_02181208[index][3];
    g_arm9_02181208[index][2] = g_arm9_02100D08[angle];
    g_arm9_02181208[index][1] = -g_arm9_02100D08[angle];
}
