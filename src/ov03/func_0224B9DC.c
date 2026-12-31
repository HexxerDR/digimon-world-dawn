#include "types.h"
#include "ov03_hb.h"
#include "nitro_hwreg.h"

typedef volatile u32 vu32_9DC;

void func_ov03_0224B9DC(s32 which, u32 mask)
{
    if (which == 1) {
        u32 t = (*(vu32_9DC *)REG_DB_DISPCNT_ADDR & 0x1f00) >> 8;
        u32 u = *(vu32_9DC *)REG_DB_DISPCNT_ADDR & ~0x1f00;
        *(vu32_9DC *)REG_DB_DISPCNT_ADDR = u | ((t & ~mask) << 8);
    } else {
        u32 t = (*(vu32_9DC *)REG_DISPCNT_ADDR & 0x1f00) >> 8;
        u32 u = *(vu32_9DC *)REG_DISPCNT_ADDR & ~0x1f00;
        *(vu32_9DC *)REG_DISPCNT_ADDR = u | ((t & ~mask) << 8);
    }
}
