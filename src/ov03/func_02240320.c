#include "types.h"
#include "nitro_hwreg.h"

typedef volatile u16 vu16;

extern u8 data_02250EB4[];
extern u8 data_02002F54[];
extern u8 data_02250ECC[];
extern u8 data_02003758[];
extern u8 data_02250EE4[];
extern u8 data_02003294[];

void sub_0222fcb8(s32, s32);

void func_ov03_02240320(void)
{
    sub_0222fcb8((s32)data_02250EB4, (s32)data_02002F54);
    sub_0222fcb8((s32)data_02250ECC, (s32)data_02003758);
    sub_0222fcb8((s32)data_02250EE4, (s32)data_02003294);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}
