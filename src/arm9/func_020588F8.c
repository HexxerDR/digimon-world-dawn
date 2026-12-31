#include "types.h"
#include "arm9_j.h"

extern u32 data_0216CF5C[];

void func_arm9_020588F8(u32 v)
{
    u32 *p = (u32 *)&data_0216CF5C;
    p[3] = v;
}
