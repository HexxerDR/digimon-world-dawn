#include "types.h"

extern u8 *sub_02082320(char *, s32);
extern void sub_0202de40(void);
extern void sub_0202de5c(void);
extern void sub_0204c19c(void);
extern void sub_0204c1b4(void);
extern char g_arm9_020DA0A0[];
extern u8 g_arm9_021F81D0[];

void func_arm9_020DA05C(void)
{
    u8 *o = sub_02082320(g_arm9_020DA0A0, 0x118);
    *(u16 *)(o + 0x78) = 0;
    *(u16 *)(o + 0x7a) = 0;
    *(u16 *)(o + 0x94) = g_arm9_021F81D0[0];
    sub_0202de40();
    sub_0202de5c();
    sub_0204c19c();
    sub_0204c1b4();
}
