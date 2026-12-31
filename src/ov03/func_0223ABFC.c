#include "types.h"
#include "ov03_hb.h"
#include "nitro_hwreg.h"

typedef volatile u16 vu16;

extern void sub_0222fcb8(s32, s32);
extern u8 data_02250C74[];
extern u8 data_02250C88[];
extern u8 data_02250CA0[];
extern u8 data_02250CB8[];
extern u8 data_02003688[];
extern u8 data_02002F54[];
extern u8 data_02003758[];
extern u8 data_02003294[];

void func_ov03_0223ABFC(void)
{
    sub_0222fcb8((s32)data_02250C74, (s32)data_02003688);
    sub_0222fcb8((s32)data_02250C88, (s32)data_02002F54);
    sub_0222fcb8((s32)data_02250CA0, (s32)data_02003758);
    sub_0222fcb8((s32)data_02250CB8, (s32)data_02003294);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG0CNT = (reg_G2_BG0CNT & ~3) | 2;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}
