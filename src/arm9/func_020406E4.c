#include "types.h"
#include "arm9_ca.h"

extern u8 *func_arm9_02062370(s32);
extern void sub_0206486c(u16, u8, s16, s16, s8);

void func_arm9_020406E4(s32 p)
{
    u16 a = func_arm9_02049800(p);
    u8 b = func_arm9_02049800(p);
    u16 c = func_arm9_02049800(p);
    s8 d = func_arm9_02049800(p);
    u8 *e;
    if (func_arm9_0202EAFC(0xc1d) != 0) {
        return;
    }
    e = func_arm9_02062370(c);
    if (e == 0) {
        return;
    }
    sub_0206486c(a, b, *(s16 *)(e + 2), *(s16 *)(e + 6), d);
}
