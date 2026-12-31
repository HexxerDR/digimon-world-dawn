#include "types.h"

extern s32 func_arm9_02049800(s32);
extern s32 func_arm9_02049880(s32);
extern s32 *sub_02032B4C(s32);
extern s32 func_arm9_0202EAFC(s32);
extern s32 sub_02030698(s32);
extern void sub_0206143c(u16, s32, s32, u16, s32);
extern void func_arm9_02061B58(s32, s32);

void func_arm9_0203F934(s32 p)
{
    u16 a;
    u16 d;
    u16 g;
    s32 e;
    s32 b;
    s32 c;

    a = func_arm9_02049800(p);
    b = func_arm9_02049800(p);
    c = func_arm9_02049800(p);
    d = func_arm9_02049800(p);
    e = func_arm9_02049880(p);
    g = func_arm9_02049800(p);

    if (func_arm9_0202EAFC(0xc1d) != 0) {
        return;
    }
    if (a >= 10000) {
        a = sub_02030698(sub_02032B4C(a - 10000)[1]);
    }
    sub_0206143c(a, b, c, d, g);
    func_arm9_02061B58(g, e);
}

