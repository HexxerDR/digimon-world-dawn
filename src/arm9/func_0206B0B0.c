#include "types.h"
#include "arm9_j.h"

extern u8 g_arm9_0217F0E8[];

void func_arm9_0206B0B0(s16 idx, u16 a, u16 b, u16 c, s16 d)
{
    u8 *p;
    p = g_arm9_0217F0E8 + idx * 0xb8;
    if ((p[1] & 1) == 0) {
        return;
    }
    p[1] = p[1] | 2;
    *(u16 *)(p + 6) = a;
    *(u16 *)(p + 8) = b;
    *(u16 *)(p + 0xa) = c;
    *(s16 *)(p + 0xc) = d;
}
