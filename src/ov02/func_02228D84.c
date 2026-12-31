#include "types.h"
#include "ov02_a.h"
#include "nitro_hwreg.h"

#define REG_POWCNT1 (reg_GX_POWCNT)

/* 0x02228D84: apply the LCD swap flag (POWCNT1 bit 15); vblank callback queued by 0x0222AD28 */
void func_ov02_02228D84(void) {
    REG_POWCNT1 = (g_Battle->unk4828 << 15) | (REG_POWCNT1 & ~0x8000);
}
