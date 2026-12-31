#include "types.h"
#include "nitro_hwreg.h"
extern u8 data_ov003_02250bc4[];
extern void GX_LoadBG2Scr(void);

typedef volatile u16 vu16;

extern void sub_0222fcb8(void *, void *);

void func_ov03_02237B4C(void)
{
    u16 t;

    sub_0222fcb8((void *)data_ov003_02250bc4, (void *)GX_LoadBG2Scr);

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
