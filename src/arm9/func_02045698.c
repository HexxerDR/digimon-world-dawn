#include "types.h"
#include "arm9_ca.h"

extern void sub_020548cc(s32, s32, s32, s32, s32);

void func_arm9_02045698(s32 p)
{
    s32 a = func_arm9_02049800(p);
    s32 b = func_arm9_02049800(p);
    s32 c = func_arm9_02049800(p);
    s32 d = func_arm9_02049800(p);
    s32 e = func_arm9_02049800(p);
    sub_020548cc(a, b, c, d, e);
}
