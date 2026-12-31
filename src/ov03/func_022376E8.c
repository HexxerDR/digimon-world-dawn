#include "types.h"

extern void sub_0224adec(s32, s32, s32, s32);
extern void sub_0224ba38(s32, s32);
extern void sub_02233b00(void *);
extern u8 data_02253AA8;
extern u8 data_0223769C[];

void func_ov03_022376E8(void)
{

    sub_0224adec(2, 0, 0x15, 8);
    sub_0224ba38(0, 0x15);
    if (data_02253AA8 != 0)
    {
        sub_0224adec(2, 1, 1, 8);
        sub_0224ba38(1, 1);
    }
    sub_02233b00(data_0223769C);
}
