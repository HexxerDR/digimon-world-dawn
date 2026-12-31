#include "types.h"
#include "arm9_ha.h"

extern char g_arm9_020CB9C8[];
u8 *sub_02082320(char *, s32);

void func_arm9_020CB990(void)
{
    u8 *p = sub_02082320(g_arm9_020CB9C8, 0x118);

    *(u8 *)(p + 0xd6) = 0;
    *(u8 *)(p + 0xd8) = 0;
    *(u8 *)(p + 0xd9) = 0;
    *(u16 *)(p + 0xc4) = 0;
    *(u8 *)(p + 0xc8) = 9;
    *(u8 *)(p + 0xc9) = 0;
}
