#include "types.h"
#include "arm9_j.h"

extern u8 data_021EDB1C[];

u16 func_arm9_0208119C(void)
{
    u8 *p = (u8 *)&data_021EDB1C;
    return *(u16 *)(p + 0x1a);
}
