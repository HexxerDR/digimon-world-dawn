#include "types.h"
#include "ov03_hb.h"

extern u8 data_022350F8[];
extern u8 data_02241258[];
extern s32 sub_0224aecc(s32);
extern s32 sub_02233a60(void);
extern void sub_02233aec(s32, s32);
extern void sub_02233b00(void *);

void func_ov03_02234884(void)
{
    s32 r;
    if (sub_0224aecc(1) != 0) {
        return;
    }
    if (sub_0224aecc(0) != 0) {
        return;
    }
    r = sub_02233a60();
    switch (r) {
    default:
        return;
    case 0:
        sub_02233aec(0, 1);
        sub_02233b00(data_022350F8);
        return;
    case 1:
        sub_02233aec(1, 1);
        sub_02233b00(data_02241258);
        return;
    }
}
