#include "types.h"
#include "arm9_j.h"

extern u8 g_02180F84[];

void func_arm9_02074D00(u16 a, u16 b, u16 c)
{
    u8 *p;
    p = *(u8 **)(g_02180F84 + 0x18);
    if (p == 0) {
        return;
    }
    *(u16 *)(p + 0x20) = a;
    *(u16 *)(p + 0x22) = b;
    *(u16 *)(p + 0x24) = a;
    *(u16 *)(p + 0x28) = c;
    *(u16 *)(p + 0x2a) = 0;
    p[0x56] = 0;
}
