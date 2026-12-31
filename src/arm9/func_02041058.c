#include "types.h"

extern s32 func_arm9_02049800(s32);
extern s32 func_arm9_0202EAFC(s16);
extern void sub_020659c0(u8, s32, s32, s32);

void func_arm9_02041058(s32 p)
{
    u16 a = func_arm9_02049800(p);
    s32 b = func_arm9_02049800(p);
    s32 c = func_arm9_02049800(p);
    s8 d = func_arm9_02049800(p);
    if (func_arm9_0202EAFC(0xc1d) != 0) {
        return;
    }
    sub_020659c0(a, b, c, d);
}
