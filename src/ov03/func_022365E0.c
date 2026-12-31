#include "types.h"

extern u8 data_02253A9C;
extern u8 data_0223671C[];
extern void sub_0224434c(void);
extern void sub_02244d2c(void);
extern void sub_02244d90(s32);
extern void sub_02234488(void *);
extern void sub_022344f8(void);
extern void sub_02233b00(void *);

void func_ov03_022365E0(s32 a)
{
    if (a == 2) {
        sub_0224434c();
        data_02253A9C = 1;
        sub_02244d2c();
        sub_02244d90(0x10);
    } else if (a == 3) {
        data_02253A9C = 2;
        sub_02244d2c();
        sub_02244d90(0x12);
    } else {
        data_02253A9C = 0;
        sub_02244d2c();
        sub_02244d90(0x12);
    }
    sub_02234488(0);
    sub_022344f8();
    sub_02233b00(data_0223671C);
}
