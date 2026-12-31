#include "types.h"
#include "arm9_ca.h"

extern void sub_02065784(u8, s32, s32, s8);
extern void sub_0206561c(u8, s32, s32, s8);

void func_arm9_02040F00(s32 p)
{
    u16 a = func_arm9_02049800(p);
    s32 b = func_arm9_02049800(p);
    s32 c = func_arm9_02049800(p);
    s32 d = func_arm9_02049800(p);
    if (d >= 1000) {
        sub_02065784(a, b, c, d - 1000);
        return;
    }
    sub_0206561c(a, b, c, d);
}
