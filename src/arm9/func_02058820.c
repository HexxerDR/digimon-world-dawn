#include "types.h"
#include "arm9_j.h"

extern u8 data_0216CF5C[];

void func_arm9_02058820(u8 v)
{
    u8 *p = (u8 *)&data_0216CF5C;
    p[2] = v;
}
