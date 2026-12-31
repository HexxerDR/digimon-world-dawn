#include "types.h"
#include "nitro_hwreg.h"
extern u8 data_ov003_02250a7c[];

typedef volatile u16 vu16;
extern u8 data_02003294[];
extern void sub_0222fcb8(void *, void *);

void func_ov03_0223552C(void)
{
    sub_0222fcb8((void *)data_ov003_02250a7c, data_02003294);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}
