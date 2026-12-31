#include "types.h"
#include "arm9_j.h"

extern u8 g_02180F84[];

void func_arm9_02074D34(u16 a, u16 b, u16 c) {
    u8 *o = *(u8 **)(g_02180F84 + 0x18);
    if (o == 0) {
        return;
    }
    *(u16 *)(o + 0x42) = a;
    *(u16 *)(o + 0x44) = b;
    *(u16 *)(o + 0x46) = c;
    o[0x58] = 1;
}
