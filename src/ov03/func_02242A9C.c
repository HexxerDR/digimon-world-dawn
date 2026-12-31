#include "types.h"
#include "nitro_hwreg.h"
extern u8 data_ov003_0225102c[];
extern u8 data_ov003_02251044[];
extern u8 data_ov003_0225105c[];
extern void GX_LoadBG2Char(void);
extern void GX_LoadBG2Scr(void);
extern void GX_LoadBGPltt(void);

typedef volatile u16 vu16;

extern void sub_0222fcb8(s32, s32);

void func_ov03_02242A9C(void)
{

    sub_0222fcb8((u32)data_ov003_0225102c, (u32)GX_LoadBG2Char);
    sub_0222fcb8((u32)data_ov003_02251044, (u32)GX_LoadBGPltt);
    sub_0222fcb8((u32)data_ov003_0225105c, (u32)GX_LoadBG2Scr);
    reg_G2S_DB_BG0CNT = (u16)((reg_G2S_DB_BG0CNT & ~3) | 3);
    reg_G2S_DB_BG1CNT = (u16)((reg_G2S_DB_BG1CNT & ~3) | 3);
    reg_G2_BG0CNT = (u16)((reg_G2_BG0CNT & ~3) | 3);
    reg_G2_BG1CNT = (u16)((reg_G2_BG1CNT & ~3) | 3);
    reg_G2_BG2CNT = (u16)((reg_G2_BG2CNT & ~3) | 3);
}
