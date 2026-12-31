#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0217ED74[];

void func_arm9_0206DFE0(s16 a, u16 b)
{
    u8 *e;
    e = g_arm9_0217ED74 + (s16)a * 0x9c;
    if ((e[1] & 1) == 0) {
        return;
    }
    e[1] = e[1] | 2;
    *(u16 *)(e + 10) = b;
    *(s32 *)(e + 0xc) = -1;
}
