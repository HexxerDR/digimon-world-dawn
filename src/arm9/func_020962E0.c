#include "types.h"

extern s32 data_021F4C84;

s32 sub_02093bb0(s32);
void sub_02096084(s32, s32, s32);
s32 sub_0208da00(s32);
void sub_02093b0c(s32);

s32 func_arm9_020962E0(s32 a)
{
    s32 r5;
    s32 r4;

    r5 = sub_02093bb0(1);
    r4 = sub_02093bb0(4);
    sub_02096084(r5, a, r4);
    data_021F4C84 = 4;
    if (sub_0208da00(r4) == 0) {
        return 0xc;
    }
    sub_02093b0c(2);
    return 0x11;
}
