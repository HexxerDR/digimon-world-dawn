#include "types.h"
#include "arm9_j.h"
#include "nitro_hwreg.h"

void func_arm9_02030234(u32 p0)
{
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xFFCFFFEF) | p0;
}
