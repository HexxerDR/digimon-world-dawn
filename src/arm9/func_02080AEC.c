#include "types.h"
#include "arm9_j.h"

extern u8 data_0218EA20[];

u16 func_arm9_02080AEC(void)
{
    u8 *p = (u8 *)&data_0218EA20;
    return *(u16 *)(p + 0x12);
}
