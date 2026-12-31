#include "types.h"
#include "arm9_cb.h"

extern void sub_020d3c34(u8 *);
extern char g_arm9_020D3D34[];
extern u8 g_arm9_020D3D08[];
extern s32 g_arm9_021F8158;

void func_arm9_020D3BD0(void)
{
    u8 *p = sub_02082320(g_arm9_020D3D34, 0x110);
    *(u8 **)(p + 0x10) = g_arm9_020D3D08;
    *(s32 *)(p + 0x1c) = 0;
    sub_020d3c34(p);
    g_arm9_021F8158 = sub_020824b8(p);
}
