#include "types.h"
#include "arm9_j.h"

s32 func_arm9_02049880(s32);
s32 func_arm9_02049800(s32);
void sub_020479ac(s32, s32);

void func_arm9_02045F80(s32 a)
{
    s32 u;
    s32 x;
    s32 y;
    u = func_arm9_02049880(a);
    x = func_arm9_02049800(a);
    y = func_arm9_02049800(a);
    if (x != y) {
        return;
    }
    sub_020479ac(a, u);
}
