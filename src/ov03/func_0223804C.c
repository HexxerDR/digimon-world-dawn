#include "types.h"
#include "nitro_hwreg.h"

typedef volatile u16 vu16;

extern void sub_0222fcb8(void *, void *);
extern u8 data_02250BD8[];
extern u8 data_02003294[];

void func_ov03_0223804C(void)
{

    sub_0222fcb8(data_02250BD8, data_02003294);
    reg_G2S_DB_BG0CNT = (u16)((reg_G2S_DB_BG0CNT & ~3) | 3);
    reg_G2S_DB_BG1CNT = (u16)((reg_G2S_DB_BG1CNT & ~3) | 3);
    reg_G2_BG0CNT = (u16)((reg_G2_BG0CNT & ~3) | 3);
    reg_G2_BG1CNT = (u16)((reg_G2_BG1CNT & ~3) | 3);
    reg_G2_BG2CNT = (u16)((reg_G2_BG2CNT & ~3) | 3);
}
