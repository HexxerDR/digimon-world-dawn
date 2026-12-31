#include "types.h"
#include "arm9_j.h"

extern u32 data_0216CF5C[];

u32 func_arm9_02058888(void)
{
    u32 *p = (u32 *)&data_0216CF5C;
    return p[2];
}
