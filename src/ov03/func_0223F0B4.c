#include "types.h"
#include "ov03_h.h"

extern u8 data_0223F048[];
void sub_0224adec(s32, s32, s32, s32);
void sub_0224ba38(s32, s32);
void sub_02233b00(void *);

void func_ov03_0223F0B4(void)
{
    sub_0224adec(2, 0, 0x15, 8);
    sub_0224ba38(0, 0x15);
    sub_02233b00(&data_0223F048[0x34]);
}
