#include "types.h"
#include "arm9_ca.h"

void func_arm9_02033EBC(s32 a, s32 b, s32 c)
{
    if (a > 999) {
        a = 999;
    }
    if (b > 0x3b) {
        b = 0x3b;
    }
    if (c > 0x3b) {
        c = 0x3b;
    }
    g_arm9_02134BE0[0x38d] = a * 0x38400 + b * 0xf00 + c * 0x40;
}
