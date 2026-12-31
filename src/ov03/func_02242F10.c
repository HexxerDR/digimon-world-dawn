#include "types.h"
extern void endScene2(void);

extern u8 data_02253B38;
extern s32 sub_0224aecc(s32);
extern void sub_0222f86c(void);
extern void sub_0224adec(s32, s32, s32, s32);
extern void sub_02233b00(void *);

void func_ov03_02242F10(void)
{

    if (sub_0224aecc(1) != 0) {
        return;
    }
    sub_0222f86c();
    if ((u8)(data_02253B38 + 0xfe) <= 1) {
        sub_0224adec(3, 1, 1, 8);
    }
    sub_0224adec(3, 0, 0x15, 8);
    sub_02233b00((void *)endScene2);
}
