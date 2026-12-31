#include "types.h"

extern s32 func_arm9_02049800(s32);
extern s32 func_arm9_0202EAFC(s16);
extern void sub_02065840(u8, s32, s32, s8);
extern void sub_020656d0(u8, s32, s32, s8);

void func_arm9_02040F78(s32 p)
{
    u16 a;
    s32 b;
    s32 c;
    s32 d;

    a = func_arm9_02049800(p);
    b = func_arm9_02049800(p);
    c = func_arm9_02049800(p);
    d = func_arm9_02049800(p);
    if (func_arm9_0202EAFC(0xc1d) != 0) {
        return;
    }
    if (d >= 0x3e8) {
        sub_02065840(a, b, c, d - 0x3e8);
    } else {
        sub_020656d0(a, b, c, d);
    }
}
