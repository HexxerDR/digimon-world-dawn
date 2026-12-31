#include "types.h"

extern s32 func_arm9_02049800(s32);
extern s32 func_arm9_0202EAFC(s32);
extern u8 *func_arm9_02062370(s32);
extern void sub_0206486c(u16, u8, s16, s16, s8);

void func_arm9_02040A08(s32 p)
{
    u16 a = func_arm9_02049800(p);
    u8 b = func_arm9_02049800(p);
    u16 c = func_arm9_02049800(p);
    s32 d = func_arm9_02049800(p);
    s32 e = func_arm9_02049800(p);
    s8 f = func_arm9_02049800(p);
    u8 *q;

    if (func_arm9_0202EAFC(0xc1d) != 0) {
        return;
    }
    q = func_arm9_02062370(c);
    if (q != 0) {
        sub_0206486c(a, b, *(s16 *)(q + 2) + d, *(s16 *)(q + 6) + e, f);
    }
}
