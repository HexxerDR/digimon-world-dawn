#include "types.h"
#include "arm9_j.h"

extern s16 g_arm9_02181C38[];

void sub_0204edbc(s32 a, s32 b, s32 c);

void func_arm9_0207A014(s32 param_1, s32 param_2)
{
    sub_0204edbc(6, param_1, param_2 + 0x10);
    *(s16 *)g_arm9_02181C38 = (s16)param_2;
}
