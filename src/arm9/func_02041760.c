#include "types.h"

extern s32 func_arm9_02049800(s32);
extern s32 func_arm9_0202EAFC(s16);
extern void sub_0204cbb4(u16, u16, u8 *);
extern u8 g_arm9_0218A504[];
extern u8 g_arm9_0218A560[];

void func_arm9_02041760(s32 p)
{
    u16 a = func_arm9_02049800(p);
    u16 b = func_arm9_02049800(p);
    u16 c = func_arm9_02049800(p);
    if (func_arm9_0202EAFC(0xc1d) != 0) {
        return;
    }
    *(u16 *)(g_arm9_0218A504 + 0x5c) = a | (b << 5) | (c << 10);
    sub_0204cbb4(0x4000, 1, g_arm9_0218A560);
}
