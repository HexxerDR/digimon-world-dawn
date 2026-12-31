#include "types.h"

extern u8 g_arm9_02132894[];

u16 func_arm9_0200CB30(void)
{
    return *(u16 *)(g_arm9_02132894 + 0xc);
}
