#include "types.h"

extern u8 g_arm9_021FA884[];

void func_arm9_020DE2FC(void)
{
    u8 *p;

    p = (u8 *)(*(u32 *)g_arm9_021FA884 + 0x1000);
    p = *(u8 **)(p + 0x228);
    p[0x200] = 1;
}
