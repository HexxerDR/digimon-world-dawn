#include "types.h"
#include "arm9_j.h"

extern u16 data_0216C5A8[];

void func_arm9_020548AC(u16 v)
{
    u16 *p = (u16 *)&data_0216C5A8;
    p[3] = v;
}
