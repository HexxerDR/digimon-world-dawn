#include "types.h"
#include "arm9_ha.h"

extern u8 *g_arm9_021FA884;

void func_arm9_020DDFD8(void)
{
    u8 *p = g_arm9_021FA884;
    u16 v = *(u16 *)(p + 4);
    *(u16 *)(p + 4) = v & ~0x80;
}
