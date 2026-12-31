#include "types.h"
#include "arm9_ha.h"

extern u8 *g_arm9_021FA884;

void func_arm9_020DDFF4(void)
{
    *(s32 *)(g_arm9_021FA884 + 0x1234) = 0;
}
