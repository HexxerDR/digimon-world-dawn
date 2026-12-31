#include "types.h"
#include "arm9_j.h"
#include "nitro_hwreg.h"

void func_arm9_020302D4(s16 param_1, s16 param_2, s16 param_3, s16 param_4)
{
    u16 *r = (u16 *)REG_DB_BG2CNT_ADDR;

    *r = (*r & 0x43) | param_1 << 14 | param_2 << 7 | param_3 << 8 | param_4 << 2;
}
