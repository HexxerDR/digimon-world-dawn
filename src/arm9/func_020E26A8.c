#include "types.h"
#include "arm9_cb.h"
#include "nitro_hwreg.h"

extern void sub_0202eb88(s32);
extern void sub_0204b62c(s32, s16, s16);
extern void sub_0204b64c(s32, s16, s16);
extern void sub_0204e82c(s32, s32);
extern void sub_0204e848(s32, s32);
extern void sub_020d3a8c(s32, s32, s32);
extern void sub_020d3aa4(s32);
extern void sub_0204becc_r(s32);

void func_arm9_020E26A8(void)
{
    s32 i;
    s32 x;
    s32 y;
    sub_0202de40();
    sub_0202de5c();
    sub_0202eb88(0xb);
    reg_GX_POWCNT = reg_GX_POWCNT | 0x8000;
    i = 0;
    x = i;
    y = i;
    for (; i < 4; i++) {
        sub_0204b62c(i, x, x);
        sub_0204b64c(i, y, y);
    }
    sub_0204e82c(0, 1);
    sub_0204e848(0, 1);
    sub_020d3a8c(1, 0xe, 0xd);
    sub_020d3aa4(1);
    sub_0204becc_r(0x1c);
}
