#include "types.h"
#include "arm9_d.h"

extern u8 g_02173DC0[];
extern u32 g_arm9_0217A310[];
extern u32 g_0217101C[];
extern u32 g_arm9_02176A10[];
extern u32 g_02170F5C[];
extern u32 g_arm9_02172FD8[];
extern s8 g_arm9_0217E308[];
extern u8 g_arm9_0217DF8C[];
extern u32 g_arm9_021721F0[];
extern s8 g_arm9_0217DC10[];
extern u32 g_arm9_02174DC0[];
extern s8 g_arm9_0217E684[];
extern u32 g_arm9_02171408[];
/* One file variable per value: sizes ascend from 0x02170F38 on (ten halfwords, four words, then the tables).
   The order of the definitions follows from the addresses. */
u16 g_02170F3C = 0;
u16 g_02170F38 = 0;
u16 g_02170F3A = 0;
s16 g_02170F4A = 0;
u16 g_02170F48 = 0;
s16 g_02170F46 = 0;
u16 g_02170F44 = 0;
u16 g_02170F42 = 0;
u16 g_02170F40 = 0;
u16 g_02170F3E = 0;
s32 g_02170F4C = 0;
s32 g_02170F50 = 0;
s32 g_02170F54 = 0;
s32 g_02170F58 = 0;
extern void sub_0201A154(u8 *, s32, s32);

void func_arm9_0206018C(void)
{
    s32 i;
    u8 *p;

    sub_0201A154(g_02173DC0, -1, 0x1000);
    __clear(g_arm9_0217A310, 0x3900);
    p = (u8 *)g_arm9_0217A310;
    i = 0;
    do {
        g_0217101C[i] = (u32)p;
        i = i + 1;
        p = p + 0x130;
    } while (i < 0x30);
    __clear(g_arm9_02176A10, 0x3900);
    p = (u8 *)g_arm9_02176A10;
    i = 0;
    do {
        g_02170F5C[i] = (u32)p;
        i = i + 1;
        p = p + 0x130;
    } while (i < 0x30);
    __clear(g_arm9_02172FD8, 0xde8);
    sub_0201A154((u8 *)g_arm9_0217E308, 0, 0x37a);
    sub_0201A154(g_arm9_0217DF8C, 0xff, 0x37a);
    __clear(g_arm9_021721F0, 0xde8);
    sub_0201A154((u8 *)g_arm9_0217DC10, 0, 0x37a);
    __clear(g_arm9_02174DC0, 0x1c50);
    sub_0201A154((u8 *)g_arm9_0217E684, 0, 0x38a);
    __clear(g_arm9_02171408, 0xde8);
    g_02170F54 = -1;
    g_02170F58 = -1;
    g_02170F44 = 0xffff;
    g_02170F3E = 0xffff;
    g_02170F3C = 0;
    g_02170F40 = 0;
    g_02170F4A = -1;
    g_02170F46 = -1;
    g_02170F48 = 0x300;
    g_02170F38 = 0x300;
}