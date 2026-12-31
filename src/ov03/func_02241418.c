#include "types.h"

// name in pokediamond's asm: ov13_022308D4 (template endScene2, shape 0.72, used as a guide)

s32 sub_0224aecc(s32);
s32 sub_0222f7f8(void);
void sub_0222fd60(void);
void sub_0222f998(void);
void sub_02249ee0(void *);
void sub_0224b9dc(s32, s32);
void sub_02233aec(s32, s32);
void sub_02233b00(void *);
void sub_02233ab0(s32, s32);
void sub_0223c338(s32);

extern s32 data_02253B24;
extern u8 data_02253B20;
extern s8 data_02253B1C;
extern u8 data_02241258[];
extern u8 data_022403E4[];
extern u8 data_0223877C[];
extern u8 data_0223FE3C[];
extern u8 data_0223E890[];

void func_ov03_02241418(void)
{
    if (sub_0224aecc(1) != 0) {
        return;
    }
    if (sub_0224aecc(0) != 0) {
        return;
    }
    if (sub_0222f7f8() == 0) {
        return;
    }

    sub_0222fd60();
    sub_0222f998();
    sub_02249ee0((void *)data_02253B24);
    sub_0224b9dc(1, 1);
    sub_0224b9dc(0, 0x14);

    if (data_02253B20 == 0) {
        sub_02233aec(2, 0);
        sub_02233b00(data_02241258);
        return;
    }

    switch (data_02253B1C) {
    case 0:
        sub_02233aec(2, 1);
        sub_02233b00(data_022403E4);
        break;
    case 1:
        sub_02233aec(2, 1);
        sub_02233b00(data_0223877C);
        break;
    case 2:
        sub_02233aec(2, 1);
        sub_02233b00(data_0223FE3C);
        break;
    case 3:
        sub_02233aec(2, 0);
        sub_02233ab0(0, 0);
        sub_0223c338(1);
        sub_02233b00(data_0223E890);
        break;
    }
}
