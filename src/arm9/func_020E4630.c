#include "types.h"
#include "arm9_aa.h"
#include "nitro_hwreg.h"

extern void sub_0202de40(void);
extern void sub_0202de5c(void);
extern void sub_0202eb88(s32);
extern void sub_0204b62c(s32, s16, s16);
extern void sub_0204b64c(s32, s16, s16);
extern void sub_0204e82c(s32, s32);
extern void sub_0204e848(s32, s32);
extern void sub_02060440(s32);
extern void sub_0204edbc(s32, s32, s8);
extern void sub_0204ef08(s32, s32, s32);
extern void sub_02285174();
extern void sub_020d3a8c(s32, s32, s32);
extern void sub_020d3aa4(s32);

void func_arm9_020E4630(u8 *o)
{
    s32 i;
    volatile u16 *reg = (volatile u16 *)REG_POWCNT_ADDR;

    sub_0202de40();
    sub_0202de5c();
    sub_0202eb88(4);
    sub_0202eb88(5);
    *reg = *reg | 0x8000;
    for (i = 0; i < 4; i++) {
        sub_0204b62c(i, 0, 0);
        sub_0204b64c(i, 0, 0);
    }
    sub_0204e82c(0, 1);
    sub_0204e848(0, 1);
    sub_02060440(0x100);
    sub_0204edbc(2, -1, 0xf);
    sub_0204edbc(0, -1, 0xe);
    sub_0204edbc(4, -1, 0xd);
    sub_0204edbc(5, -1, 0xc);
    sub_0204edbc(1, -1, 0xb);
    sub_0204ef08(2, -1, 0xf);
    sub_0204ef08(0, -1, 0xe);
    sub_0204ef08(4, -1, 0xf);
    sub_0204ef08(5, -1, 0xf);
    sub_02285174(0, 2, 0);
    *(s16 *)(o + 0x34) = -1;
    *(s16 *)(o + 0x36) = -1;
    *(s32 *)(o + 0x1c) = 0;
    sub_020d3a8c(1, 8, 0xc);
    sub_020d3aa4(1);
}
