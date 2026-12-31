#include "types.h"
#include "arm9_cb.h"

extern u32 g_arm9_02181808[];
extern u8 g_arm9_02181008[];
extern u8 g_arm9_02181108[];
extern u8 g_arm9_02181004[];
extern u32 g_arm9_02181408[];
extern u8 g_arm9_02181308[];
extern u8 g_arm9_02181208[];

void func_arm9_0207524C(void)
{
    sub_02007478(0xc0, g_arm9_02181808, 0x400);
    sub_02007444(0xff, (s32)g_arm9_02181008, 0x100);
    sub_0201A154(g_arm9_02181108, 0, 0x100);
    g_arm9_02181004[3] = 0x7f;
    g_arm9_02181004[0] = 0x1f;
    sub_02007478(0xc0, g_arm9_02181408, 0x400);
    sub_02007444(0xff, (s32)g_arm9_02181308, 0x100);
    sub_0201A154(g_arm9_02181208, 0, 0x100);
    g_arm9_02181004[1] = 0x7f;
    g_arm9_02181004[2] = 0x1f;
}
