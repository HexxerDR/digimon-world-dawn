#include "types.h"
#include "ov03_hb.h"

extern s32 data_02253A84;
extern u8 data_02253A80;
extern u8 data_02241258[];
extern u8 data_022364EC[];
extern s32 sub_0224aecc(s32);
extern void sub_0222fd60(void);
extern void sub_0222f998(void);
extern void sub_02249ee0(void *);
extern void sub_0224b9dc(s32, s32);
extern void sub_02233aec(s32, s32);
extern void sub_02233b00(void *);

void func_ov03_02234C14(void)
{
    if (sub_0224aecc(1) != 0) {
        return;
    }
    if (sub_0224aecc(0) != 0) {
        return;
    }
    sub_0222fd60();
    sub_0222f998();
    sub_02249ee0((void *)data_02253A84);
    sub_0224b9dc(1, 1);
    sub_0224b9dc(0, 0x14);
    switch (data_02253A80) {
    default:
        return;
    case 0:
        sub_02233aec(1, 0);
        sub_02233b00(data_02241258);
        return;
    case 1:
        sub_02233aec(0, 0);
        sub_02233b00(data_022364EC);
        return;
    }
}
