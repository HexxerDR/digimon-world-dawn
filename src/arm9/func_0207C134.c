#include "types.h"
#include "arm9_j.h"

extern u8 g_02187770[];

void func_arm9_0207C134(s32 i, s16 v)
{
    u8 *p;
    if (i < 0) {
        return;
    }
    if (i >= 0x83) {
        return;
    }
    p = g_02187770 + i * 0x58;
    if (!(*(u16 *)(p + 0x1a) & 1)) {
        return;
    }
    *(s16 *)(p + 0x34) = v;
    *(s16 *)(p + 0x36) = 0;
    *(s16 *)(p + 0x2c) = 0;
}
