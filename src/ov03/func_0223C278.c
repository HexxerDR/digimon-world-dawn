#include "types.h"
#include "nitro_hwreg.h"
extern u8 data_ov003_02250d4c[];
extern void GX_LoadBG2Scr(void);

typedef volatile u16 vu16;

extern void sub_0222fcb8(s32, s32);

void func_ov03_0223C278(void)
{

    sub_0222fcb8((u32)data_ov003_02250d4c, (u32)GX_LoadBG2Scr);
    reg_G2S_DB_BG0CNT = (u16)((reg_G2S_DB_BG0CNT & ~3) | 3);
    reg_G2S_DB_BG1CNT = (u16)((reg_G2S_DB_BG1CNT & ~3) | 3);
    reg_G2_BG0CNT = (u16)((reg_G2_BG0CNT & ~3) | 3);
    reg_G2_BG1CNT = (u16)((reg_G2_BG1CNT & ~3) | 3);
    reg_G2_BG2CNT = (u16)((reg_G2_BG2CNT & ~3) | 3);
}
