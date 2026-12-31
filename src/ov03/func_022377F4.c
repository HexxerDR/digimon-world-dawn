#include "types.h"
#include "ov03_hb.h"

extern u8 data_02253AA8;
extern u8 data_022376E8[];
extern void sub_02237758(void);
extern void sub_0222fbb4(s32);
extern s32 sub_0222f9dc(s32, s32, s32);
extern void sub_02233b00(void *);

void func_ov03_022377F4(void)
{
    sub_02237758();
    sub_0222fbb4(0x20);
    data_02253AA8 = sub_0222f9dc(0x3c, -1, 0);
    sub_02233b00(data_022376E8);
}
