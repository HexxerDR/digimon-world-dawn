#include "types.h"
#include "arm9_j.h"

extern u8 data_0216C0F8[];

u8 func_arm9_02053DAC(void)
{
    u8 *p = (u8 *)&data_0216C0F8;
    return p[1];
}
