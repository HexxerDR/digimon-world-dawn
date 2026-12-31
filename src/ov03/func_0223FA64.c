#include "types.h"
#include "ov03_hb.h"

extern s32 sub_0224aecc(s32);
extern s32 sub_0222f7f8(void);
extern void sub_0222f198(void);
extern void sub_0224b1a0(s32);
extern void sub_0222f998(void);
extern void sub_0224b9dc(s32, s32);
extern void sub_02234724(void);
extern void sub_02233aec(s32, s32);
extern void sub_02233b00(void *);
extern u8 data_02253B04;
extern u8 data_02241A08[];
extern u8 data_0223F18C[];

void func_ov03_0223FA64(void)
{
    if (sub_0224aecc(0) != 0) {
        return;
    }
    if (data_02253B04 == 0) {
        if (sub_0224aecc(1) != 0) {
            return;
        }
    }
    if (sub_0222f7f8() == 0) {
        return;
    }
    sub_0222f198();
    sub_0224b1a0(0);
    if (data_02253B04 == 0) {
        sub_0222f998();
        sub_0224b9dc(1, 1);
    }
    sub_0224b9dc(0, 0x15);
    if (data_02253B04 == 0) {
        sub_02234724();
        sub_02233aec(2, 1);
        sub_02233b00(data_02241A08);
        return;
    }
    sub_02233aec(0, 0);
    sub_02233b00(data_0223F18C);
}
