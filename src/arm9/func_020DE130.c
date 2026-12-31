#include "types.h"

extern u8 *g_arm9_021FA884;

void func_arm9_020DE130(s32 a, s32 b, s32 c, s32 d)
{
    u8 *v = g_arm9_021FA884;

    if (d != v[0x1238]) {
        if (d == v[0x1239]) {
            *(u16 *)(v + 4) |= 0x20;
        }
    }
    g_arm9_021FA884[0x1238] = 0xff;
    g_arm9_021FA884[0x1239] = 0xff;
}
