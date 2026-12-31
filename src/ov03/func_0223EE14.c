#include "types.h"

extern u8 data_02253AF8;
extern u8 data_02241A08[];
extern u8 data_0223F69C[];

s32 sub_0224aecc(s32);
s32 sub_0222f7f8(void);
void sub_0222f198(void);
void sub_0224b1a0(s32);
void sub_0222f998(void);
void sub_0224b9dc(s32, s32);
void sub_02234724(void);
void sub_02233aec(s32, s32);
void sub_02233b00(void *);

void func_ov03_0223EE14(void)
{
    if (sub_0224aecc(0) != 0) {
        return;
    }
    if (data_02253AF8 == 0) {
        if (sub_0224aecc(1) != 0) {
            return;
        }
    }
    if (sub_0222f7f8() == 0) {
        return;
    }
    sub_0222f198();
    sub_0224b1a0(0);
    if (data_02253AF8 == 0) {
        sub_0222f998();
        sub_0224b9dc(1, 1);
    }
    sub_0224b9dc(0, 0x15);
    if (data_02253AF8 == 0) {
        sub_02234724();
        sub_02233aec(2, 1);
        sub_02233b00(data_02241A08);
    } else {
        sub_02233aec(0, 0);
        sub_02233b00(data_0223F69C);
    }
}
