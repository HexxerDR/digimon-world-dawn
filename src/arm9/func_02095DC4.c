#include "types.h"

u16 *sub_02093bb0(s32);

void func_arm9_02095DC4(u32 n)
{
    u16 *p;

    p = sub_02093bb0(0x10);
    p += 0x680;
    if (n > 0xd) {
        n = 0xd;
    }
    p[0xb] |= 1 << (n - 1);
}
