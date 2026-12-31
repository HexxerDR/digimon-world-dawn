#include "types.h"
#include "arm9_j.h"
#include "nitro_hwreg.h"

void func_arm9_02030300(s32 a, s32 b, s32 c, s32 d, s32 e)
{
    u16 *reg = (u16 *)REG_DB_BG1CNT_ADDR;
    *reg = (*reg & 0x43) | (a << 14) | (b << 7) | (c << 8) | (d << 2) | (e << 13);
}
