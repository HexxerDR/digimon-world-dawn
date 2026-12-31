#include "types.h"
#include "ov03_hb.h"

extern u8 data_02235618[];
extern s32 sub_0224aecc(s32);
extern void sub_0224adec(s32, s32, s32, s32);
extern void sub_02233b00(void *);

void func_ov03_0223565C(void)
{
    if (sub_0224aecc(1) != 0) {
        return;
    }
    sub_0224adec(3, 1, 0x3f, 0x40);
    sub_0224adec(3, 0, 0x3f, 0x40);
    sub_02233b00(data_02235618);
}
