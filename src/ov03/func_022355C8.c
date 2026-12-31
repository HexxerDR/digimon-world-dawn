#include "types.h"
#include "ov03_hb.h"

extern u8 data_02253A88;
extern u8 data_022354D0[];
extern void sub_0223552c(void);
extern void sub_02230010(s32);
extern void sub_0222f9dc(s32, s32, s32);
extern void sub_0222fbb4(s32);
extern void sub_02233b00(void *);

void func_ov03_022355C8(void)
{
    data_02253A88 = 0;
    sub_0223552c();
    sub_02230010(0x12);
    sub_0222f9dc(0x3b, -1, 0);
    sub_0222fbb4(0x17);
    sub_02233b00(data_022354D0);
}
