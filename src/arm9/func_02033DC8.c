#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_02138BE0[];

void func_arm9_02033DC8(void)
{
    *(u32 *)(g_arm9_02138BE0 + 0xc68) = 0;
}
