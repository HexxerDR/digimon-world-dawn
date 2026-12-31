#include "types.h"
#include "nitro_hwreg.h"

extern void sub_0222fcb8(s32, s32);
extern u8 data_02250B88[];
extern u8 data_02003294[];

void func_ov03_022370F8(void)
{
    volatile u16 *r;

    sub_0222fcb8((s32)data_02250B88, (s32)data_02003294);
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
