#include "types.h"
#include "arm9_cb.h"

extern void sub_020d4458(u8 *);
extern char g_arm9_020D4534[];
extern u8 g_arm9_020D4500[];
extern s32 g_arm9_021F815C;

void func_arm9_020D43F4(void)
{
    u8 *p = sub_02082320(g_arm9_020D4534, 0x110);
    *(u8 **)(p + 0x10) = g_arm9_020D4500;
    *(s32 *)(p + 0x1c) = 0;
    sub_020d4458(p);
    g_arm9_021F815C = sub_020824b8(p);
}
