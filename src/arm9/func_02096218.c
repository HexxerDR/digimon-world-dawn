#include "types.h"

s32 sub_02093bb0(s32);
s32 sub_0209b1c8(void);
void sub_02093b0c(s32);

s32 func_arm9_02096218(void)
{
    sub_02093bb0(8);
    if (sub_0209b1c8() == 0)
    {
        return 0xe;
    }
    sub_02093b0c(3);
    return 0x11;
}
