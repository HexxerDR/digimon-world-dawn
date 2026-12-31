#include "types.h"
#include "arm9_j.h"

extern u8 data_0216C5A8[];

void func_arm9_0205488C(u8 v)
{
    u8 *p = (u8 *)&data_0216C5A8;
    p[4] = v;
}
