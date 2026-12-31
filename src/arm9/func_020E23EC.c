#include "types.h"
#include "arm9_aa.h"
#include "nitro_hwreg.h"

extern s32 sub_020340e0(void);
extern s32 sub_020304f4(void);
extern u8 *sub_02082320(void *, s32);
extern s32 sub_020824b8(void);
extern void sub_0202de40(void);
extern void sub_0202de5c(void);
extern void sub_0202eb88(s32);
extern void sub_0204b62c(s32, s16, s16);
extern void sub_0204b64c(s32, s16, s16);
extern void sub_0204e82c(s32, s32);
extern void sub_0204e848(s32, s32);
extern void sub_020d3a8c(s32, s32, s32);
extern void sub_020d3aa4(s32);
extern void sub_0204ef08(s32, s32, s32);
extern u8 g_arm9_020E2510[];
extern u8 g_arm9_021FA8AC[];

void func_arm9_020E23EC(void)
{
    u8 *o;
    s32 i;
    s32 v = -1;

    if (sub_020340e0() > 0) {
        v = 0;
    }
    if (v == -1) {
        if (sub_020304f4() == 0x28) {
            v = 1;
        }
    }
    if (v == -1) return;
    o = sub_02082320(g_arm9_020E2510, 0x110);
    *(s32 *)(g_arm9_021FA8AC + 4) = sub_020824b8();
    *(s32 *)(o + 0x20) = v;
    sub_0202de40();
    sub_0202de5c();
    sub_0202eb88(0xb);
    {
        volatile u16 *reg = (volatile u16 *)REG_POWCNT_ADDR;
        *reg = *reg | 0x8000;
    }
    for (i = 0; i < 4; i++) {
        sub_0204b62c(i, 0, 0);
        sub_0204b64c(i, 0, 0);
    }
    sub_0204e82c(0, 1);
    sub_0204e848(0, 1);
    sub_020d3a8c(1, 0, 2);
    sub_020d3aa4(0);
    sub_0204ef08(2, -1, 0xf);
    *(s32 *)(o + 0x1c) = 0;
}
