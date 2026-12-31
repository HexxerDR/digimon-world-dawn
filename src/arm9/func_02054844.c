#include "types.h"
#include "arm9_j.h"

extern u8 data_0216C5A8[];

u8 func_arm9_02054844(void)
{
    u8 *p = (u8 *)&data_0216C5A8;
    return p[5];
}
