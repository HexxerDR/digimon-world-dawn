#include "types.h"

extern u8 *data_02253B50;
extern void sub_020075bc(void *, void *, s32);

void func_ov03_022449D4(void *a)
{
    sub_020075bc(data_02253B50 + 0x440, a, 0x20);
}
