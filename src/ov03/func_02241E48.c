#include "types.h"
#include "ov03_hb.h"
#include "nitro_hwreg.h"

typedef volatile u16 vu16;

extern void sub_0222fcb8(s32, s32);
extern u8 data_02250FAC[];
extern u8 data_02250FC4[];
extern u8 data_02250FDC[];
extern u8 data_02002F54[];
extern u8 data_02003758[];
extern u8 data_02003294[];

void func_ov03_02241E48(void)
{
    sub_0222fcb8((s32)data_02250FAC, (s32)data_02002F54);
    sub_0222fcb8((s32)data_02250FC4, (s32)data_02003758);
    sub_0222fcb8((s32)data_02250FDC, (s32)data_02003294);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}
