#include "types.h"
#include "arm9_ha.h"

u8 *sub_02082320(char *, s32);
extern char g_arm9_020CC398[];

void func_arm9_020CC370(void)
{
    u8 *p = sub_02082320(g_arm9_020CC398, 0x11a);
    *(u16 *)(p + 0x60) = 0;
    *(u16 *)(p + 0x64) = 0;
}
