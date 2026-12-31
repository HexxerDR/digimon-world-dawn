#include "types.h"
#include "arm9_j.h"
extern u8 data_021710dc[];

void func_arm9_02063EE8(u8 *p0)
{
    *(s32 *)(p0 + 0xEC) = 2;
    *(u8 **)(p0 + 0xF0) = p0;
    *(u32 *)(p0 + 0xF4) = (u32)data_021710dc;
}
