#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0217F258[];

void func_arm9_02068F00(s16 idx, u16 a, u16 b, u16 c, u16 d, u16 e)
{
    u8 *p;
    p = g_arm9_0217F258 + idx * 0x1b4;
    if ((p[1] & 1) == 0) {
        return;
    }
    *(u16 *)(p + 0xd0) = a;
    *(u16 *)(p + 0xd2) = b;
    *(u16 *)(p + 0xd4) = c;
    *(u16 *)(p + 0xd6) = d;
    *(u16 *)(p + 0xd8) = e;
}
