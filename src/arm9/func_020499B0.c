#include "types.h"
#include "nitro_hwreg.h"

void func_arm9_020499B0(void) {
    volatile u16 *p = (volatile u16 *)REG_BG0CNT_ADDR;
    volatile u16 *q = (volatile u16 *)REG_DB_BG1CNT_ADDR;
    p[0] = p[0] & ~3;
    p[1] = (p[1] & ~3) | 1;
    p[2] = (p[2] & ~3) | 2;
    p[3] = (p[3] & ~3) | 3;
    reg_G2S_DB_BG0CNT = reg_G2S_DB_BG0CNT & ~3;
    q[0] = (q[0] & ~3) | 1;
    q[1] = (q[1] & ~3) | 2;
    q[2] = (q[2] & ~3) | 3;
}
