#include "types.h"
#include "ov03_hb.h"

extern s32 sub_0224aecc(s32);
extern void sub_0222f86c(void);
extern void sub_0224adec(s32, s32, s32, s32);
extern void sub_02233b00(void *);
extern u8 data_02253A88;
extern u8 data_02235204[];

void func_ov03_022352DC(void)
{
    if (sub_0224aecc(1) != 0) {
        return;
    }
    sub_0222f86c();
    if (data_02253A88 == 0) {
        sub_0224adec(3, 1, 1, 8);
    }
    sub_0224adec(3, 0, 0x15, 8);
    sub_02233b00(data_02235204);
}
