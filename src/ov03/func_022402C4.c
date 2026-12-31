#include "types.h"
#include "ov03_hb.h"

extern u8 data_02240278[];
extern void sub_0224adec(s32, s32, s32, s32);
extern void sub_0224ba38(s32, s32);
extern void sub_02233b00(void *);

void func_ov03_022402C4(void)
{
    sub_0224adec(2, 1, 1, 8);
    sub_0224adec(2, 0, 0x15, 8);
    sub_0224ba38(1, 1);
    sub_0224ba38(0, 0x15);
    sub_02233b00(data_02240278);
}
