#include "types.h"
#include "ov03_hb.h"
#include "nitro_hwreg.h"

typedef volatile u16 vu16;

extern u8 data_02250BB0[];
extern u8 data_02003294[];
extern void sub_0222fcb8(s32, s32);

void func_ov03_02237758(void)
{
    vu16 *a;
    vu16 *b;
    vu16 *c;
    vu16 *d;
    vu16 *e;
    s32 t;

    sub_0222fcb8((s32)data_02250BB0, (s32)data_02003294);

    a = (vu16 *)REG_DB_BG0CNT_ADDR;
    b = (vu16 *)REG_DB_BG1CNT_ADDR;
    c = (vu16 *)REG_BG0CNT_ADDR;
    d = (vu16 *)REG_BG1CNT_ADDR;

    t = *a;
    t &= ~3;
    t |= 3;
    *a = t;

    t = *b;
    t &= ~3;
    t |= 3;
    *b = t;

    t = *c;
    t &= ~3;
    t |= 3;
    *c = t;

    t = *d;
    t &= ~3;
    t |= 3;
    *d = t;

    e = (vu16 *)REG_BG2CNT_ADDR;
    t = *e;
    t &= ~3;
    t |= 3;
    *e = t;
}
