#include "types.h"
#include "ov02_a.h"
#include "nitro_hwreg.h"

/* 0x02228EFC: clear sub-screen BLDCNT (vblank callback) */
void func_ov02_02228EFC(void) {
    reg_G2S_DB_BLDCNT = 0;
}
