#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_0214AFF8[];

void func_arm9_020427B0(s16 a, s16 b)
{
    sub_0204cd5c(0, 0x100, 0, a, b);
    sub_0204cd5c(0x900, 0x100, 0, a, b);
    sub_0204cd5c(0xa00, 0x300, 0, a, b);
    g_arm9_0214AFF8[5] = 0;
}
