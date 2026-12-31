#include "types.h"
#include "arm9_j.h"

extern s32 tbl_02135A28[];

void func_arm9_020309A4(s32 i, s32 v)
{
    tbl_02135A28[i] = v;
}
