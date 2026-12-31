#include "types.h"
#include "arm9_ca.h"

extern s16 sub_020497b0(u8 *, s16);
extern u8 g_arm9_0214B048[];

void func_arm9_02041D84(u8 *a)
{
    s16 *q = *(s16 **)(a + 0x18);
    s16 x = q[0];
    s16 r = sub_020497b0(a, q[1]);
    s32 off = (x + 0x7ff7) * 2;
    *(s16 *)(g_arm9_0214B048 + off) = *(s16 *)(g_arm9_0214B048 + off) + r;
    *(s32 *)(a + 0x18) = *(s32 *)(a + 0x18) + 4;
}
