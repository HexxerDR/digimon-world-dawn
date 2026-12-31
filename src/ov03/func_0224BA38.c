#include "types.h"
#include "ov03_hb.h"
#include "nitro_hwreg.h"

void func_ov03_0224BA38(s32 a, u32 b)
{
    if (a == 1) {
        u32 t = reg_GXS_DB_DISPCNT & 0x1f00;
        reg_GXS_DB_DISPCNT = (reg_GXS_DB_DISPCNT & ~0x1f00) | (((t >> 8) | b) << 8);
    } else {
        u32 t = reg_GX_DISPCNT & 0x1f00;
        reg_GX_DISPCNT = (reg_GX_DISPCNT & ~0x1f00) | (((t >> 8) | b) << 8);
    }
}
