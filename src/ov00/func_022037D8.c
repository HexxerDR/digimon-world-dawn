#include "types.h"

extern u8 data_0218A504[];

void func_ov00_022037D8(s32 v)
{
    *(u16 *)(data_0218A504 + 0x5e) = v;
}
