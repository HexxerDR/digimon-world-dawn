#include "types.h"
#include "arm9_ca.h"

extern u8 *func_arm9_02062370(s32);
extern void sub_02062b8c(u8 *, s32);

void func_arm9_02041478(s32 p)
{
    u16 a = func_arm9_02049800(p);
    s32 b = func_arm9_02049800(p);
    u8 *o;
    if (func_arm9_0202EAFC(0xc1d) != 0) return;
    o = func_arm9_02062370(a);
    if (o == 0) return;
    sub_02062b8c(o, b);
}
