#include "types.h"
#include "ov03_hb.h"

extern s32 sub_022469e0(void);
extern void sub_02244d90(s32);
extern void sub_022469f4(void);
extern void sub_02233b00(void *);
extern u8 data_02253B38;
extern u8 data_02242BB8[];

void func_ov03_02242C30(void)
{
    switch (sub_022469e0()) {
    case 1:
        data_02253B38 = 3;
        sub_02244d90(6);
        break;
    case 0:
        data_02253B38 = 1;
        sub_02244d90(7);
        break;
    default:
        return;
    }
    sub_022469f4();
    sub_02233b00(data_02242BB8);
}
