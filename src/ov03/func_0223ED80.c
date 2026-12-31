#include "types.h"

extern u8 data_02253AF8;
extern u8 data_0223EF74[];
extern u8 data_0223ED48[];
extern s32 sub_02234668(void);
extern void sub_02233b00(void *);
extern void sub_02244d2c(void);
extern void sub_02244d90(s32);
extern void sub_02246a40(s32, s32, s32, s32, s32);
extern void sub_0222f7c8(void);

void func_ov03_0223ED80(void)
{
    switch (sub_02234668()) {
    case 2:
        data_02253AF8 = 1;
        sub_02233b00(data_0223EF74);
        break;
    case 4:
        data_02253AF8 = 0;
        sub_02244d2c();
        sub_02244d90(9);
        sub_02246a40(0xd, 1, 1, -1, 0);
        sub_0222f7c8();
        sub_02233b00(data_0223ED48);
        break;
    default:
        break;
    }
}
