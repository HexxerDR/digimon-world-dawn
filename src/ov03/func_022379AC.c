#include "types.h"
#include "ov03_hb.h"

extern s32 sub_022469c4(void);
extern void sub_0224adec(s32, s32, s32, s32);
extern void sub_02233b00(void *);
extern u8 data_02253AB4;
extern u8 data_02237934[];

void func_ov03_022379AC(void)
{
    if (sub_022469c4() != 0) {
        return;
    }
    if (data_02253AB4 == 0) {
        sub_0224adec(3, 1, 1, 8);
    }
    sub_0224adec(3, 0, 0x15, 8);
    sub_02233b00(data_02237934);
}
