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
extern void sub_020d3a8c(s32, s32, s32);
extern void sub_020d3aa4(s32);
extern void sub_0204ef08(s32, s32, s32);
extern void sub_02007528(void *, s32, s32);
extern void sub_020075bc(u8 *, void *, s32);
extern s32 func_arm9_020CC8C4(void);
extern void sub_020d9a9c(void (*)(void));
extern void func_arm9_020E0DFC(void);
extern void func_arm9_020D8DDC(s32, s32, s32);
extern u8 g_arm9_02135A00[];
extern u8 g_arm9_021357C8[];
extern u8 g_arm9_0213AA10[];
extern u8 g_arm9_021387C8[];

void func_arm9_020E0E9C(u8 *o)
{
    s32 i;
    volatile u16 *reg = (volatile u16 *)REG_POWCNT_ADDR;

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
    sub_02007528(o + 0x24, 0, 0x30);
    sub_020075bc(g_arm9_02135A00, o + 0x28, 0xc);
    *(u16 *)(o + 0x34) = (func_arm9_020CC8C4() == 1) + 0x10;
    *(s32 *)(o + 0x38) = *(s32 *)(g_arm9_021357C8 + 0x234);
    *(s32 *)(o + 0x3c) = *(s32 *)(g_arm9_021357C8 + 0x24c);
    sub_020075bc(g_arm9_0213AA10, o + 0x44, 0x10);
    *(s32 *)(o + 0x40) = *(s32 *)(g_arm9_021387C8 + 0xa2c);
    sub_020d9a9c(func_arm9_020E0DFC);
    *(s32 *)(o + 0x54) = 0;
    func_arm9_020D8DDC(8, 0, 0);
    *(s32 *)(o + 0x1c) = 0;
}
