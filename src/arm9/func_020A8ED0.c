#include "types.h"

extern u8 data_020A8E98[];

s32 sub_02008ee4(s32, s32);
void sub_02008f0c(s32, void *);
s32 sub_020a909c(s32, s32, s32, u16);
void func_arm9_0200043C(s32);

s32 func_arm9_020A8ED0(void)
{
    s32 r;

    while (sub_02008ee4(4, 1) == 0) {
    }
    sub_02008f0c(4, data_020A8E98);
    for (;;) {
        if (sub_020a909c(7, 0, 0, 0) == 1) {
            break;
        }
        func_arm9_0200043C(0x40000);
    }
    return 1;
}

