#include "types.h"
#include "arm9_ha.h"

extern u8 g_arm9_021F8154[];

void func_arm9_020D3A8C(u8 a, u8 b, u8 c)
{
    g_arm9_021F8154[3] = a;
    g_arm9_021F8154[2] = b;
    g_arm9_021F8154[1] = c;
}
