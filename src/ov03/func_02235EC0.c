#include "types.h"

extern s32 data_02253A98;
extern void *data_02253A94;
extern u8 data_02253A90;
extern u8 data_02253A8C;
extern u8 data_022350F8[];
extern u8 data_02235DB0[];
extern u8 data_022355C8[];
extern u8 data_02237194[];

s32 sub_0224aecc(s32);
s32 sub_0222f7f8(void);
void sub_0224c4b8(s32);
void sub_0222fd60(void);
void sub_0222f998(void);
void sub_02249ee0(void *);
void sub_0224b9dc(s32, s32);
void sub_02233aec(s32, s32);
void sub_02233b00(void *);

void func_ov03_02235EC0(void)
{
    s32 unused;

    if (sub_0224aecc(1) != 0) {
        return;
    }
    if (sub_0224aecc(0) != 0) {
        return;
    }
    if (sub_0222f7f8() == 0) {
        return;
    }
    sub_0224c4b8(data_02253A98);
    sub_0222fd60();
    sub_0222f998();
    sub_02249ee0(data_02253A94);
    sub_0224b9dc(1, 1);
    sub_0224b9dc(0, 0x14);
    if (data_02253A90 == 0) {
        sub_02233aec(0, 0);
        sub_02233b00(data_022350F8);
        return;
    }
    switch (data_02253A8C) {
    case 0:
        sub_02233aec(0, 1);
        sub_02233b00(data_02235DB0);
        return;
    case 1:
        sub_02233aec(0, 1);
        sub_02233b00(data_022355C8);
        return;
    case 2:
        sub_02233aec(0, 1);
        sub_02233b00(data_02237194);
        return;
    default:
        return;
    }
}
