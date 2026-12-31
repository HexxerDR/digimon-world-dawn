#include "types.h"
#include "arm9_d.h"
#include "nitro_hwreg.h"

extern s32 sub_020cdcc4(void);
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
extern u8 g_arm9_020E3CCC[];
extern s32 g_arm9_021FA8B8;

static inline BOOL IsZero(s32 x)
{
    return x == 0;
}

void func_arm9_020E3BC8(void)
{
    u8 *o;
    s32 i;

    BOOL ok = (sub_020cdcc4() == 0);
    if (!ok) return;
    o = sub_02082320(g_arm9_020E3CCC, 0x110);
    g_arm9_021FA8B8 = sub_020824b8();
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
