#include "types.h"
#include "arm9_cb.h"

extern u8 g_arm9_02187770[];

void func_arm9_0207C034(s32 idx, u8 b, u16 c)
{
    u8 *p;

    if (idx < 0) {
        return;
    }
    if (idx >= 0x83) {
        return;
    }
    p = g_arm9_02187770 + idx * 0x58;
    if ((*(u16 *)(p + 0x1a) & 1) == 0) {
        return;
    }
    p[0x30] = b;
    *(u16 *)(p + 0x34) = c;
    *(u16 *)(p + 0x36) = 0;
    *(u16 *)(p + 0x2c) = 0;
}
