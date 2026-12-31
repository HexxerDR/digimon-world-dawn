#include "types.h"

extern u8 data_020A8E98[];

s32 sub_02008ee4(s32, s32);
void sub_02008f0c(s32, void *);
void sub_02005cc8(s32, s32);
s32 sub_020a909c(s32, s32, s32, s32);
void func_arm9_0200043C(s32);

void func_arm9_020A8F88(s32 a, s32 b, s32 c)
{
    while (sub_02008ee4(4, 1) == 0)
    {
    }
    sub_02008f0c(4, data_020A8E98);
    sub_02005cc8(c, b);
    for (;;)
    {
        if (sub_020a909c(2, a, b, c) == 1)
        {
            return;
        }
        func_arm9_0200043C(0x40000);
    }
}
