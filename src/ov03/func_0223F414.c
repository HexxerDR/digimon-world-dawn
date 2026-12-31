#include "types.h"
extern void func_ov03_0223F340(void);

extern s32 sub_0224aecc(s32);
extern void sub_0222f86c(void);
extern void sub_0224adec(s32, s32, s32, s32);
extern void sub_02233b00(void *);
extern u8 data_02253AFC;

void func_ov03_0223F414(void)
{
    if (sub_0224aecc(1) != 0) {
        return;
    }
    sub_0222f86c();
    if (data_02253AFC == 0) {
        sub_0224adec(3, 1, 1, 8);
    }
    sub_0224adec(3, 0, 0x15, 8);
    sub_02233b00((void *)func_ov03_0223F340);
}
