#include "types.h"

extern u8 g_ov00_0218A504[];

void func_ov00_022037C8(u16 v)
{
    *(u16 *)(g_ov00_0218A504 + 0x50) = v;
}
