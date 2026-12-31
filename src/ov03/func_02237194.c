#include "types.h"
#include "ov03_hb.h"

extern u8 data_02253AA0;
extern u8 data_0223709C[];
extern void sub_022370f8(void);
extern void sub_02230010(s32);
extern void sub_0222f9dc(s32, s32, s32);
extern void sub_0222fbb4(s32);
extern void sub_02233b00(void *);

void func_ov03_02237194(void)
{
    data_02253AA0 = 0;
    sub_022370f8();
    sub_02230010(0x13);
    sub_0222f9dc(0x3c, -1, 0);
    sub_0222fbb4(0x1b);
    sub_02233b00(data_0223709C);
}
