#include "types.h"

extern s32 sub_0224aecc(s32);
extern void sub_0222f86c(void);
extern void sub_0222f7c8(void);
extern void sub_0224adec(s32, s32, s32, s32);
extern void sub_02233b00(void *);
extern u8 *data_02253AD4;
extern u8 data_0223934C[];

void func_ov03_02239570(void)
{

    if (sub_0224aecc(1) != 0) {
        return;
    }
    if (data_02253AD4[0x54] != 0) {
        sub_0222f86c();
    } else {
        sub_0222f7c8();
    }
    sub_0224adec(3, 1, 1, 8);
    sub_0224adec(3, 0, 0x1d, 8);
    sub_02233b00(data_0223934C);
}
