#include "types.h"
#include "nitro_hwreg.h"
extern u8 data_ov003_02250bec[];
extern u8 data_ov003_02250c04[];
extern u8 data_ov003_02250c1c[];
extern void GX_LoadBG2Char(void);
extern void GX_LoadBG2Scr(void);
extern void GX_LoadBGPltt(void);

typedef volatile u16 vu16;

extern void sub_0222fcb8(void *, void *);

void func_ov03_022386B8(void)
{
    u16 t;

    sub_0222fcb8((void *)data_ov003_02250bec, (void *)GX_LoadBG2Char);
    sub_0222fcb8((void *)data_ov003_02250c04, (void *)GX_LoadBGPltt);
    sub_0222fcb8((void *)data_ov003_02250c1c, (void *)GX_LoadBG2Scr);

    t = reg_G2S_DB_BG0CNT;
    t = (t & ~3) | 3;
    reg_G2S_DB_BG0CNT = t;

    t = reg_G2S_DB_BG1CNT;
    t = (t & ~3) | 3;
    reg_G2S_DB_BG1CNT = t;

    t = reg_G2_BG0CNT;
    t = (t & ~3) | 3;
    reg_G2_BG0CNT = t;

    t = reg_G2_BG1CNT;
    t = (t & ~3) | 3;
    reg_G2_BG1CNT = t;

    t = reg_G2_BG2CNT;
    t = (t & ~3) | 3;
    reg_G2_BG2CNT = t;
}
