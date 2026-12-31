#include "types.h"
#include "arm9_j.h"

extern s16 g_arm9_02100F08[];

s32 sub_02030794(void);
void sub_0207c078(s32 a, s16 b, s32 c);

void func_arm9_02033688(s32 param_1, s32 param_2)
{
    s32 iVar1;

    iVar1 = sub_02030794();
    sub_0207c078(param_2, g_arm9_02100F08[iVar1], -1);
}
