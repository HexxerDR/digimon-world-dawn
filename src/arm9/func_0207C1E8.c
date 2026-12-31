#include "types.h"
#include "arm9_j.h"

extern u8 g_02184A68[];

void func_arm9_0207C1E8(s32 a, u16 b)
{
    u8 *p;
    if (a < 0) {
        return;
    }
    if (a >= 0x83) {
        return;
    }
    p = g_02184A68 + a * 0x58;
    if ((*(u16 *)(p + 0x1a) & 1) != 0) {
        *(u16 *)(p + 0x1a) = b | 1;
    }
}
