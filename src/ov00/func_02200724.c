#include "types.h"

extern u8 g_ov00_022172D4[];

void func_ov00_02200724(void)
{
    *(u16 *)(g_ov00_022172D4 + 8) = 0;
    *(u16 *)(g_ov00_022172D4 + 4) = 0;
}
