#include "types.h"
#include "ov03_hb.h"

extern s32 sub_0224bb24(s32, s32);
extern s32 sub_0222b3e8(s32, s32, void *, void *, void *, s32);
extern void sub_02006fdc(void);
extern void sub_02004b48(s32);
extern s32 data_02253A78;
extern u8 data_02234608[];
extern u8 data_02234624[];
extern u8 data_02234614[];

void func_ov03_02234750(void)
{
    data_02253A78 = sub_0224bb24(0xc, -4);
    if (sub_0222b3e8(0xf, 0x40, data_02234624, data_02234614, data_02234608, 0x800) != 1) {
        sub_02006fdc();
    }
    sub_02004b48(0xa);
}
