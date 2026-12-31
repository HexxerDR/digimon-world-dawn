#include "types.h"
#include "arm9_j.h"

extern s32 data_02138BE0[];

void func_arm9_02033DB8(s32 v)
{
    s32 *p = (s32 *)&data_02138BE0;
    p[0xc68 / 4] = v;
}
