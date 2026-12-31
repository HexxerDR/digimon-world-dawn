#include "types.h"
#include "arm9_j.h"

extern u8 g_02180F84[];

void func_arm9_020748C8(void)
{
    u8 *p = *(u8 **)(g_02180F84 + 0x18);
    if (p != 0) {
        p[0x56] = 1;
    }
}
