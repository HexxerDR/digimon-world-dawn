#include "types.h"

s32 sub_02093bb0(s32);
s32 sub_02094ec0(s32);

s32 func_arm9_02095130(void)
{
    s32 unused;
    s32 r;

    r = sub_02093bb0(1);
    r = sub_02094ec0(r + 10);
    if (r == 1) {
        return 0x12;
    }
    return 0x11;
}
