#include "types.h"

extern u8 g_ov00_0218A504[];

u16 func_ov00_02203808(void)
{
    return *(u16 *)(g_ov00_0218A504 + 0x52);
}
