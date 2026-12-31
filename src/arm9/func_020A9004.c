#include "types.h"

extern u8 data_020A8E98[];

void sub_02005cac(void *, s32);
s32 sub_02008ee4(s32, s32);
void sub_02008f0c(s32, void *);
s32 sub_020a909c(s32, s32, u16, s32);
void func_arm9_0200043C(s32);

s32 func_arm9_020A9004(s32 a, s32 b, s32 c)
{
    sub_02005cac((void *)c, b);
    while (sub_02008ee4(4, 1) == 0)
    {
    }
    sub_02008f0c(4, data_020A8E98);
    for (;;)
    {
        if (sub_020a909c(1, a, b, c) == 1)
        {
            break;
        }
        func_arm9_0200043C(0x40000);
    }
    sub_02005cac((void *)c, b);
    return 1;
}
