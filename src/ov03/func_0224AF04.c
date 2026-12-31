#include "types.h"
#include "ov03_hb.h"
#include "nitro_hwreg.h"

extern s32 data_02253BA0;
extern s32 sub_0224bb24(s32, s32);
extern void sub_0200283c(s32, s32, s32);

void func_ov03_0224AF04(void)
{
    data_02253BA0 = sub_0224bb24(0x18, 4);
    sub_0200283c(REG_BLDCNT_ADDR, 0x3f, 0x10);
    sub_0200283c(REG_DB_BLDCNT_ADDR, 0x3f, 0x10);
}
