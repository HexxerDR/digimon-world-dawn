#include "types.h"
#include "arm9_j.h"

extern u8 data_0216CF5C[];

u8 func_arm9_02058868(void)
{
    u8 *p = (u8 *)&data_0216CF5C;
    return p[1];
}
