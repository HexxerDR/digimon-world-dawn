#include "types.h"

extern u8 data_02253B04[];
extern u8 data_0223FBC4[];
extern u8 data_0223F998[];

s32 sub_02234668(void);
void sub_02233b00(void *);
void sub_02244d2c(void);
void sub_02244d90(s32);
void sub_02246a40(s32, s32, s32, s32, s32);
void sub_0222f7c8(void);

void func_ov03_0223F9D0(void)
{
    s32 r;

    r = sub_02234668();
    switch (r) {
    case 1:
        data_02253B04[0] = 1;
        sub_02233b00(data_0223FBC4);
        break;
    case 4:
        data_02253B04[0] = 0;
        sub_02244d2c();
        sub_02244d90(9);
        sub_02246a40(0xd, 1, 1, -1, 0);
        sub_0222f7c8();
        sub_02233b00(data_0223F998);
        break;
    }
}
