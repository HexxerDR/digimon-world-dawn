#include "types.h"
#include "arm9_ca.h"

extern u16 g_arm9_0218A4A0[];
extern u8 g_arm9_0218A4FC[];
extern void sub_0204cba0(u16, u16, void *);

void func_arm9_02041708(s32 x)
{
    u16 a = func_arm9_02049800(x);
    u16 b = func_arm9_02049800(x);
    u16 c = func_arm9_02049800(x);
    g_arm9_0218A4A0[0x5c / 2] = a | (b << 5) | (c << 10);
    sub_0204cba0(0x4000, 1, g_arm9_0218A4FC);
}
