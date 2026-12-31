#include "types.h"
#include "ov02_a.h"
#include "nitro_hwreg.h"

/* 0x02228EE8: clear main-screen BLDCNT (vblank callback) */
void func_ov02_02228EE8(void) {
    reg_G2_BLDCNT = 0;
}
