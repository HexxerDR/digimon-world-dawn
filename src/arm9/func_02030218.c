#include "types.h"
#include "arm9_j.h"
#include "nitro_hwreg.h"

void func_arm9_02030218(s16 p0)
{
    u16 *reg = (u16 *)REG_POWCNT_ADDR;
    *reg = (*reg & ~0x8000) | (p0 << 15);
}
