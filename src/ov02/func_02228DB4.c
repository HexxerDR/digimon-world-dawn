#include "types.h"
#include "ov02_a.h"
#include "nitro_hwreg.h"

#define REG_DB_BG3CNT (reg_G2S_DB_BG3CNT)

/* 0x02228DB4 (vblank callback queued by 0x0222AD50) */
void func_ov02_02228DB4(void) {
    u8 mode = g_Battle->unk482E;
    if (mode == 0) {
        func_02000E20(0);
        REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 4;
    } else if (mode == 1) {
        func_02000E20(3);
        REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 4 | 0x4000;
    } else if (mode == 2) {
        func_02000E20(0);
        REG_DB_BG3CNT = (REG_DB_BG3CNT & 0x43) | 0x84;
    }
}
