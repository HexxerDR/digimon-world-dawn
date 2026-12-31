#include "types.h"
#include "ov03_h.h"

extern u8 data_022430A8[];
void sub_0224adec(s32, s32, s32, s32);
void sub_0224ba38(s32, s32);
void sub_02233b00(void *);

void func_ov03_022430E0(void)
{
    sub_0224adec(2, 0, 0x15, 8);
    sub_0224ba38(0, 0x15);
    sub_02233b00(data_022430A8);
}
