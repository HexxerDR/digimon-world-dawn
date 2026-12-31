#include "types.h"
#include "arm9_ha.h"

extern u8 g_arm9_021F7C24[];

void func_arm9_020CBCFC(void)
{
    if (*(u16 *)(g_arm9_021F7C24 + 6) & 2) {
        sub_02061c88();
        return;
    }
    sub_02061c68();
}
