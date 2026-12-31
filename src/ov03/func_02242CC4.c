#include "types.h"
#include "ov03_h.h"

extern u8 data_02242C98[];
s32 sub_022469e0(void);
void sub_022469f4(void);
void sub_02244d90(s32);
void sub_02233b00(void *);

void func_ov03_02242CC4(void)
{
    if (sub_022469e0() != 0) {
        return;
    }
    sub_02244d90(6);
    sub_022469f4();
    sub_02233b00(data_02242C98);
}
