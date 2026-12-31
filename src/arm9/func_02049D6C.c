#include "types.h"
#include "nitro_hwreg.h"

extern u8 g_arm9_0214C320[];

void func_arm9_02049D6C(void)
{
    reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~0x1f00) | (g_arm9_0214C320[0] << 8);
}
