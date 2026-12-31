#include "types.h"
#include "ov02_a.h"
#include "nitro_hwreg.h"

/* 0x02228EBC: write sub-screen BLDALPHA from blend1[2..3] (vblank callback) */
void func_ov02_02228EBC(void) {
    reg_G2S_DB_BLDALPHA = g_Battle->blend1[2] | (g_Battle->blend1[3] << 8);
}
