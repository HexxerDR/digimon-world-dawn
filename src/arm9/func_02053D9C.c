#include "types.h"
#include "arm9_j.h"

extern u8 data_0216C0F8[];

void func_arm9_02053D9C(u8 v)
{
    u8 *p = (u8 *)&data_0216C0F8;
    p[1] = v;
}
