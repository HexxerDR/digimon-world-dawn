#include "types.h"
#include "nitro_hwreg.h"

extern void sub_0222fcb8(s32, s32);
extern u8 data_02250E34[];
extern u8 data_02003294[];

void func_ov03_0223F0F0(void)
{
    volatile u16 *r;

    sub_0222fcb8((s32)data_02250E34, (s32)data_02003294);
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
