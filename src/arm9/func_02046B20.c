#include "arm9_j.h"

s16 sub_020497b0(u8 *, s16);
s32 func_021FAC88(void);

void func_arm9_02046B20(u8 *s)
{
    s32 v = sub_020497b0(s, *(s16 *)(*(u8 **)(s + 0x18) + 2));
    s32 w = func_021FAC88();
    if (v == w) {
        *(u16 **)(s + 0x18) += 2;
    } else {
        *(u16 **)(s + 0x18) += **(u16 **)(s + 0x18);
    }
}
