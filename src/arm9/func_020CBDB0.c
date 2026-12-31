#include "types.h"
#include "arm9_ha.h"

extern u16 g_arm9_021F7C24[];

void func_arm9_020CBDB0(void)
{
    g_arm9_021F7C24[3] |= 1;
}
