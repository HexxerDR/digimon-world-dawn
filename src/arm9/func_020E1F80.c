#include "types.h"
#include "arm9_cb.h"

extern s32 *sub_020d9c24(void);
extern void sub_020e1ff4(void);
extern s32 g_arm9_021FA8A0[];

void func_arm9_020E1F80(void)
{
    u8 *p;
    if (sub_020d9c24() == 0) return;
    if (*sub_020d9c24() == 0) return;
    p = sub_02082320((char *)sub_020e1ff4, 0x110);
    g_arm9_021FA8A0[2] = sub_020824b8(p);
    sub_0202de40();
    sub_0202de5c();
    *(s32 *)(p + 0x1c) = 0;
}
