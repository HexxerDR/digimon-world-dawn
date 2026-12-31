#include "types.h"

extern u8 g_arm9_02130848[];

u16 func_arm9_020011A8(void)
{
    return *(u16 *)(g_arm9_02130848 + 0xe);
}
