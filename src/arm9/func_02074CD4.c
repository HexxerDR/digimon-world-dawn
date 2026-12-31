#include "types.h"
#include "arm9_j.h"

extern u8 g_02180F84[];

void func_arm9_02074CD4(u16 a, u16 b, u16 c) {
    u8 *o = *(u8 **)(g_02180F84 + 0x18);
    if (o == 0) {
        return;
    }
    *(u16 *)(o + 0x3c) = a;
    *(u16 *)(o + 0x3e) = b;
    *(u16 *)(o + 0x40) = c;
    o[0x57] = 1;
}
