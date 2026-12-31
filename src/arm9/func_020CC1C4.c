#include "types.h"
#include "arm9_ha.h"

extern char g_arm9_020CC1F0[];
void func_arm9_020CBD84(u16);
u8 *sub_02082320(char *, s32);

void func_arm9_020CC1C4(u16 v)
{
    u8 *p;

    func_arm9_020CBD84(v);
    p = sub_02082320(g_arm9_020CC1F0, 0x11a);
    *(s32 *)(p + 0x1c) = 0;
    *(s32 *)(p + 0x20) = 0;
}
