#include "types.h"

extern u8 g_ov00_02217344[];

void func_ov00_02204B18(void)
{
    *(u16 *)(g_ov00_02217344 + 4) = 0xffff;
}
