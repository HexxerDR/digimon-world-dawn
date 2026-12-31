#include "types.h"
#include "arm9_cb.h"

extern void sub_020e6e84(u8 *);
extern char g_arm9_020E6FE4[];
extern u8 g_arm9_020E6F90[];
extern s32 g_arm9_021FA8D4;

void func_arm9_020E6DCC(void)
{
    u8 *p = sub_02082320(g_arm9_020E6FE4, 0x110);
    *(u8 **)(p + 0x10) = g_arm9_020E6F90;
    *(s32 *)(p + 0x20) = 0;
    sub_020e6e84(p);
    g_arm9_021FA8D4 = sub_020824b8(p);
}
