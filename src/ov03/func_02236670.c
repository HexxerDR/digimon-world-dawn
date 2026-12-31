#include "types.h"
#include "ov03_hb.h"

extern u8 data_02253A9C;
extern u8 data_022377F4[];
extern u8 data_022373F8[];
extern u8 data_02236B28[];
extern s32 sub_0224aecc(s32);
extern s32 sub_022344a0(void);
extern void sub_022301d8(void);
extern void sub_0222f198(void);
extern void sub_0224b1a0(s32);
extern void sub_0224b9dc(s32, s32);
extern void sub_02233aec(s32, s32);
extern void sub_02233b00(void *);

void func_ov03_02236670(void)
{
    if (sub_0224aecc(0) != 0) {
        return;
    }
    if (sub_022344a0() == 0) {
        return;
    }
    sub_022301d8();
    sub_0222f198();
    sub_0224b1a0(0);
    sub_0224b9dc(0, 0x15);
    sub_02233aec(0, 1);
    if (data_02253A9C == 0) {
        sub_02233b00(data_022377F4);
        return;
    }
    if (data_02253A9C == 2) {
        sub_02233b00(data_022373F8);
        return;
    }
    sub_02233b00(data_02236B28);
}
