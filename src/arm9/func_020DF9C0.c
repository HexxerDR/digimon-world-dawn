#include "types.h"
#include "arm9_cb.h"

extern char g_arm9_020DFA00[];
extern s32 g_arm9_021FA88C[];

void func_arm9_020DF9C0(u8 a)
{
    u8 *p = sub_02082320(g_arm9_020DFA00, 0x12d);

    *(s32 *)(p + 0x1c) = 0;
    *(s16 *)(p + 0x20) = 0;
    p[0x23] = a;
    g_arm9_021FA88C[1] = sub_020824b8(p);
}
