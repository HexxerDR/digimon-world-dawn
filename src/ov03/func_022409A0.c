#include "types.h"

extern u8 data_02253B10;
extern u16 data_0224FF98[][4];
extern void sub_0222fda0(s32, s32, s32, s32);
extern void sub_0222fe8c(s32, s32, s32, s32);

void func_ov03_022409A0(void)
{
    u32 b;

    b = data_02253B10;
    if (b < 4) {
        sub_0222fda0(data_0224FF98[b][0], data_0224FF98[b][2],
                     data_0224FF98[b][1], data_0224FF98[b][3]);
        return;
    }
    sub_0222fe8c(0, data_0224FF98[b][0], data_0224FF98[b][2],
                 data_0224FF98[b][1]);
}
