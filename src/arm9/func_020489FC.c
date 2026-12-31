#include "types.h"
#include "arm9_j.h"

extern void sub_0204b62c(s32, s32, s32);

void func_arm9_020489FC(u8 *p)
{
    s32 a;
    s32 b;
    s32 c;
    a = func_arm9_02049800();
    b = func_arm9_02049800(p);
    c = func_arm9_02049800(p);
    sub_0204b62c(a, b, c);
}
