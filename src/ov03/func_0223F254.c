#include "types.h"

extern u8 data_02253AFC;
extern u8 data_0223F484[];
extern u8 data_0223F21C[];

s32 sub_02234668(void);
void sub_02244d2c(void);
void sub_0223463c(void);
void sub_02233b00(void *);
void sub_02244d90(s32);
void sub_02246a40(s32, s32, s32, s32, s32);
void sub_0222f7c8(void);

void func_ov03_0223F254(void)
{
    switch (sub_02234668()) {
    case 3:
        data_02253AFC = 1;
        sub_02244d2c();
        sub_0223463c();
        sub_02233b00(data_0223F484);
        break;
    case 4:
        data_02253AFC = 0;
        sub_02244d2c();
        sub_02244d90(9);
        sub_02246a40(0xd, 1, 1, -1, 0);
        sub_0222f7c8();
        sub_02233b00(data_0223F21C);
        break;
    case 5:
        data_02253AFC = 0;
        sub_02244d2c();
        sub_02244d90(0x12);
        sub_02246a40(0xe, 1, 1, -1, 0);
        sub_0222f7c8();
        sub_02233b00(data_0223F21C);
        break;
    }
}
