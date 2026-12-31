#include "types.h"

extern u8 g_ov00_022172D4[];

void func_ov00_0220073C(void)
{
    *(u16 *)(g_ov00_022172D4 + 0xa) = 0;
    *(u16 *)(g_ov00_022172D4 + 2) = 0;
}
