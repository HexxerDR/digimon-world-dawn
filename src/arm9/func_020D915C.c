#include "types.h"
#include "arm9_d.h"
#include "nitro_hwreg.h"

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
extern void sub_02007528(void *, s32, u8);
extern void sub_020df874(u8 *, u8 *, u32);
extern s32 func_arm9_020CC8C4(void);
extern void sub_020dca24(u8 *, u8 *);
extern void sub_020d9a9c(void (*)(void));
extern void func_arm9_020D8DDC(s32, s32, s32);
extern void sub_020d90c4(void);
extern s16 g_arm9_021359C8[];
extern u8 g_arm9_021357C8[];
extern u8 g_arm9_02135A00[];
extern u8 g_arm9_021357E8[];

void func_arm9_020D915C(u8 *p)
{
    s32 i;
    u16 k;
    s32 z;
    s32 y;
    s32 ok;
    s16 v;
    volatile u16 *reg;

    sub_0202de40();
    sub_0202de5c();
    sub_0202eb88(0xb);
    reg = (volatile u16 *)REG_POWCNT_ADDR;
    *reg = *reg | 0x8000;
    z = 0;
    y = 0;
    for (i = 0; i < 4; i++) {
        sub_0204b62c(i, z, z);
        sub_0204b64c(i, y, y);
    }
    sub_0204e82c(0, 1);
    sub_0204e848(0, 1);
    sub_020d3a8c(1, 0, 2);
    sub_020d3aa4(0);
    sub_0204ef08(2, -1, 0xf);
    k = 0;
    sub_02007528(p + 0x20, 0, 0x1c);
    v = g_arm9_021359C8[0x1c];
    while (v != -1) {
        k = k + 1;
        v = *(s16 *)(g_arm9_021357C8 + k * 2 + 0x238);
    }
    sub_020df874(g_arm9_02135A00, p + 0x22, k);
    p[0x21] = k;
    ok = func_arm9_020CC8C4() != 0;
    p[0x20] = ok + 0x10;
    sub_020dca24(g_arm9_021357E8, p + 0x30);
    sub_020d9a9c(sub_020d90c4);
    *(s32 *)(p + 0x3c) = 0;
    func_arm9_020D8DDC(8, 0, 0);
    *(s32 *)(p + 0x1c) = 0;
}
