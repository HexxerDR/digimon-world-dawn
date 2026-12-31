#include "types.h"
#include "nitro_hwreg.h"

void func_ov03_02236AAC(void)
{
    volatile u16 *r;

    r = (volatile u16 *)REG_DB_BG0CNT_ADDR;
    *r = (*r & ~3) | 3;
    r = (volatile u16 *)REG_DB_BG1CNT_ADDR;
    *r = (*r & ~3) | 3;
    r = (volatile u16 *)REG_BG0CNT_ADDR;
    *r = (*r & ~3) | 3;
    r = (volatile u16 *)REG_BG1CNT_ADDR;
    *r = (*r & ~3) | 3;
    r = (volatile u16 *)REG_BG2CNT_ADDR;
    *r = (*r & ~3) | 3;
}
