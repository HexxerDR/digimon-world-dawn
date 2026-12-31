#include "types.h"
#include "arm9_j.h"

extern void sub_0204b64c(s32, s32, s32);

void func_arm9_02048A34(u8 *p)
{
    s32 a;
    s32 b;
    s32 c;
    a = func_arm9_02049800();
    b = func_arm9_02049800(p);
    c = func_arm9_02049800(p);
    sub_0204b64c(a, b, c);
}
