#include "types.h"
#include "ov03_hb.h"
#include "nitro_hwreg.h"

typedef volatile u16 vu16;

extern s32 data_02253A84;
extern u8 data_0224FC44[];
extern u8 data_02250A38[];
extern u8 data_02002F54[];
extern u8 data_02250A50[];
extern u8 data_02003758[];
extern u8 data_02250A68[];
extern u8 data_02003294[];
extern void sub_0222fcb8(s32, s32);
extern s32 sub_0222fd00(s32);
extern s32 sub_02249f1c(s32, s32, s32);

void func_ov03_02235004(void)
{
    char buf[] = "char/ybBgStep11.ncl.l";
    vu16 *p1;
    vu16 *p2;
    vu16 *p3;
    vu16 *p4;
    s32 t;

    sub_0222fcb8((s32)data_02250A38, (s32)data_02002F54);
    sub_0222fcb8((s32)data_02250A50, (s32)data_02003758);
    sub_0222fcb8((s32)data_02250A68, (s32)data_02003294);
    data_02253A84 = sub_02249f1c(sub_0222fd00((s32)buf), 0, 4);

    p1 = (vu16 *)REG_DB_BG0CNT_ADDR;
    p2 = (vu16 *)REG_DB_BG1CNT_ADDR;
    p3 = (vu16 *)REG_BG1CNT_ADDR;
    p4 = (vu16 *)REG_BG2CNT_ADDR;

    t = *p1;
    t &= ~3;
    t |= 3;
    *p1 = t;

    t = *p2;
    t &= ~3;
    t |= 3;
    *p2 = t;

    t = *p3;
    t &= ~3;
    t |= 3;
    *p3 = t;

    t = *p4;
    t &= ~3;
    t |= 3;
    *p4 = t;
}
