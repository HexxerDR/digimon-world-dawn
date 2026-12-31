#include "types.h"
#include "nitro_hwreg.h"

extern u8 g_arm9_020E1E04[];
extern s32 g_arm9_021FA8A0[];

s32 sub_020340e0(void);
u8 *sub_02082320(char *, s32);
s32 sub_020824b8(u8 *);
void sub_0202de40(void);
void sub_0202de5c(void);
void sub_0202eb88(s32);
void sub_0204b62c(s32, s16, s16);
void sub_0204b64c(s32, s16, s16);
void sub_0204e82c(s32, s32);
void sub_0204e848(s32, s32);
void sub_020d3a8c(s32, s32, s32);
void sub_020d3aa4(s32);
s32 sub_0204ef08(s32, s32, s32);

void func_arm9_020E1D0C(void)
{
    u8 *p;
    s32 i;

    if (sub_020340e0() == 2) {
        return;
    }
    p = sub_02082320((char *)g_arm9_020E1E04, 0x110);
    g_arm9_021FA8A0[0] = sub_020824b8(p);
    sub_0202de40();
    sub_0202de5c();
    sub_0202eb88(0xb);
    reg_GX_POWCNT |= 0x8000;
    for (i = 0; i < 4; i++) {
        sub_0204b62c(i, 0, 0);
        sub_0204b64c(i, 0, 0);
    }
    sub_0204e82c(0, 1);
    sub_0204e848(0, 1);
    sub_020d3a8c(1, 0, 2);
    sub_020d3aa4(0);
    sub_0204ef08(2, -1, 0xf);
    *(s32 *)(p + 0x1c) = 0;
}
