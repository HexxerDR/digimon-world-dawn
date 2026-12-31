#include "types.h"
#include "arm9_j.h"

extern u8 tbl_0216C5A4[];

void func_arm9_02054040(s32 i, u8 v)
{
    tbl_0216C5A4[i] = v;
}
