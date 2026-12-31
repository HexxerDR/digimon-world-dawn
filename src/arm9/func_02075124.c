#include "types.h"
#include "arm9_d.h"

extern u8 *sub_02082320(void *, s32);
extern void sub_0201A154_3(u8 *p, s32 b, s32 c);
extern void sub_02007444(u16 a, s32 b, s32 c);
extern u8 g_arm9_02075650[];
extern u8 g_arm9_020756EC[];
extern u8 g_arm9_0207524C[];
extern u8 g_arm9_02181004[];
extern u32 g_arm9_02181808[0x100];
extern u32 g_arm9_02181408[0x100];
extern u8 g_arm9_02181108[];
extern u8 g_arm9_02181008[];
extern u8 g_arm9_02181208[];
extern u8 g_arm9_02181308[];

void func_arm9_02075124(void)
{
    *(s32 *)(sub_02082320(g_arm9_02075650, 0xf001) + 0x10) = 0;
    *(s32 *)(sub_02082320(g_arm9_020756EC, 0xf001) + 0x10) = 0;
    *(s32 *)(sub_02082320(g_arm9_0207524C, 0x101) + 0x10) = 0;
    g_arm9_02181004[3] = 0x7f;
    g_arm9_02181004[0] = 0x1f;
    __clear(g_arm9_02181808, 0x400);
    sub_0201A154_3(g_arm9_02181108, 0, 0x100);
    sub_02007444(0xff, (s32)g_arm9_02181008, 0x100);
    g_arm9_02181004[1] = 0x7f;
    g_arm9_02181004[2] = 0x1f;
    __clear(g_arm9_02181408, 0x400);
    sub_0201A154_3(g_arm9_02181208, 0, 0x100);
    sub_02007444(0xff, (s32)g_arm9_02181308, 0x100);
}
