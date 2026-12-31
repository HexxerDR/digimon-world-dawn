#include "types.h"

extern s16 g_arm9_02100B08[];
extern s16 g_arm9_02100D08[];
extern s16 g_arm9_02181108[][4];

void func_arm9_020758CC(s32 index, s32 angle)
{
    g_arm9_02181108[index][3] = g_arm9_02100B08[angle];
    g_arm9_02181108[index][0] = g_arm9_02181108[index][3];
    g_arm9_02181108[index][2] = g_arm9_02100D08[angle];
    g_arm9_02181108[index][1] = -g_arm9_02100D08[angle];
}
