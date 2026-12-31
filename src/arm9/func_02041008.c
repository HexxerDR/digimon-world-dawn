#include "types.h"
#include "arm9_ca.h"

extern void sub_020658fc(u8, s32, s32, s8);

void func_arm9_02041008(s32 p)
{
    u16 a = func_arm9_02049800(p);
    s32 b = func_arm9_02049800(p);
    s32 c = func_arm9_02049800(p);
    s8 d = func_arm9_02049800(p);
    sub_020658fc(a, b, c, d);
}
