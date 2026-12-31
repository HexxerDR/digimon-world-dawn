#include "types.h"
#include "ov02_a.h"
#include "nitro_hwreg.h"

/* 0x02228E84: apply sub-screen blend params (vblank callback) */
void func_ov02_02228E84(void) {
    Battle *b = g_Battle;
    func_02002860((void *)REG_DB_BLDCNT_ADDR, b->blend1[0], b->blend1[1], b->blend1[2], b->blend1[3]);
}
