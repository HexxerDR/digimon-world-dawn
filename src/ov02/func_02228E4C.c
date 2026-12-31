#include "types.h"
#include "ov02_a.h"
#include "nitro_hwreg.h"

/* 0x02228E4C: apply main-screen blend params (vblank callback) */
void func_ov02_02228E4C(void) {
    Battle *b = g_Battle;
    func_02002860((void *)REG_BLDCNT_ADDR, b->blend0[0], b->blend0[1], b->blend0[2], b->blend0[3]);
}
