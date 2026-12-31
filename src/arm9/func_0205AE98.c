#include "types.h"
#include "arm9_ca.h"
#include "nitro_hwreg.h"

typedef struct { u32 mode : 3; u32 rest : 29; } Dc_0205AE98;

s32 func_arm9_0205AE98(void)
{
    Dc_0205AE98 d = *(Dc_0205AE98 *)REG_DB_DISPCNT_ADDR;
    if (d.mode == 2 || d.mode - 4 <= 1) return 1;
    return 0;
}
