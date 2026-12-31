#include "types.h"

extern void sub_0224adec(s32, s32, s32, s32);
extern void sub_0224ba38(s32, s32);
extern void sub_02233a88(s32, s32 *);
extern void sub_02233b00(void *);
extern u8 data_02241CF8[];

void func_ov03_02241D3C(void)
{
    s32 v;

    sub_0224adec(2, 0, 0x15, 8);
    sub_0224ba38(0, 0x15);
    sub_02233a88(0, &v);
    if (v == 0)
    {
        sub_0224adec(2, 1, 1, 8);
        sub_0224ba38(1, 1);
    }
    sub_02233b00(data_02241CF8);
}
