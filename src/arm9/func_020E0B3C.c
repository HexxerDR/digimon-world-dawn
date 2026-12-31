#include "types.h"
#include "arm9_ha.h"

extern u8 data_02054FA4[];

void func_arm9_020E0B3C(u8 *p)
{
    sub_02054fa4();
    sub_0202a610(2);
    sub_0202a610(0);
    *(s32 *)(p + 0x1c) = 0;
}
