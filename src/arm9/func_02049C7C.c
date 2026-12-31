#include "types.h"
#include "nitro_hwreg.h"

extern u8 g_arm9_0214C320[];

void func_arm9_02049C7C(void)
{
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | (g_arm9_0214C320[2] << 8);
}
