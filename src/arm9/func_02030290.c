#include "types.h"
#include "arm9_j.h"
#include "nitro_hwreg.h"

void func_arm9_02030290(s32 a) {
    u32 *reg = (u32 *)REG_DISPCNT_ADDR;
    *reg = (*reg & ~0x07000000) | (a << 24);
}
