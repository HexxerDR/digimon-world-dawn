#include "types.h"
#include "arm9_ca.h"
#include "nitro_hwreg.h"

typedef struct {
    u8 pad0[2];
    u8 b2;
} G0214C320;

extern G0214C320 g_arm9_0214C320;

void func_arm9_02049BE8(void)
{
    reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | (g_arm9_0214C320.b2 << 8);
}
