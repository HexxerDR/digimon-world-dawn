#include "types.h"
#include "arm9_j.h"

extern s16 g_arm9_02100F08[];

s32 sub_02030794(void);
void sub_0207c034(s32 a, s16 b, s32 c);

void func_arm9_0203365C(s32 param_1, s32 param_2)
{
    s32 iVar1;

    iVar1 = sub_02030794();
    sub_0207c034(param_2, g_arm9_02100F08[iVar1], -1);
}
