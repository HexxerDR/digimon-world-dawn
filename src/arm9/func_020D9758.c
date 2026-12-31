#include "types.h"
#include "arm9_d.h"
#include "nitro_hwreg.h"

extern s32 sub_020dca74(u8 *);
extern u32 sub_02080aac(void);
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
extern u8 g_arm9_021357E8[];
extern u8 g_arm9_020D9870[];
extern s32 g_arm9_021F8190[];

void func_arm9_020D9758(void)
{
    u32 go;
    u8 *e;
    s32 i;
    volatile u16 *reg = (volatile u16 *)REG_POWCNT_ADDR;

    go = 1;
    if (sub_020dca74(g_arm9_021357E8) < 0x10) {
        go = 0;
    }
    if ((sub_02080aac() & 0x2000) != 0) {
        go = 1;
    }
    if (go == 0) {
        return;
    }
    e = sub_02082320(g_arm9_020D9870, 0x110);
    g_arm9_021F8190[1] = sub_020824b8();
    sub_0202de40();
    sub_0202de5c();
    sub_0202eb88(0xb);
    *reg = *reg | 0x8000;
    for (i = 0; i < 4; i++) {
        sub_0204b62c(i, 0, 0);
        sub_0204b64c(i, 0, 0);
    }
    sub_0204e82c(0, 1);
    sub_0204e848(0, 1);
    sub_020d3a8c(1, 0, 2);
    sub_020d3aa4(0);
    sub_0204ef08(2, -1, 0xf);
    *(s32 *)(e + 0x1c) = 0;
}
