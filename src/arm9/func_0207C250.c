#include "types.h"
#include "arm9_j.h"

extern u8 g_02184A68[];

void func_arm9_0207C250(s32 a, u16 b)
{
    u8 *p;
    u16 v;
    if (a < 0) {
        return;
    }
    if (a >= 0x83) {
        return;
    }
    p = g_02184A68 + a * 0x58;
    v = *(u16 *)(p + 0x1a);
    if ((v & 1) != 0) {
        *(u16 *)(p + 0x1a) = v | b;
    }
}
