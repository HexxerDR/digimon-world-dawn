#include "types.h"
#include "ov03_h.h"

extern s32 data_02253B4C;
s32 sub_0224bb24(s32, s32);

void func_ov03_022440F0(void)
{
    if (data_02253B4C != 0) {
        return;
    }
    data_02253B4C = sub_0224bb24(0x1e60, 0x20);
}
