#include "types.h"

extern u8 data_0218A4A0[];

void func_ov00_022037B8(s32 v)
{
    *(u16 *)(data_0218A4A0 + 0x50) = v;
}
