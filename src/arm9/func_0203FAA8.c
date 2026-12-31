#include "types.h"
extern s32 func_arm9_02049800(s32);
extern s32 func_arm9_02049880(s32);
extern s32 func_arm9_0202EAFC(s16);
extern s32 *sub_02032B4C(s32);

extern s32 sub_02030698(s32);
extern void sub_0206143c(u16, s32, s32, u16, s32);
extern void func_arm9_02061B58(s32, s32);
extern s32 g_arm9_0214B148[];

void func_arm9_0203FAA8(s32 p)
{
    u16 a;
    u16 d;
    u16 f;
    s32 e;
    s32 b;
    s32 c;
    s32 g;

    a = func_arm9_02049800(p);
    b = func_arm9_02049800(p);
    c = func_arm9_02049800(p);
    d = func_arm9_02049800(p);
    e = func_arm9_02049880(p);
    f = func_arm9_02049800(p);
    g = func_arm9_02049880(p);
    if (func_arm9_0202EAFC(0xc1d) == 0) {
        if (a >= 0x2710) {
            a = sub_02030698(sub_02032B4C(a - 0x2710)[1]);
        }
        sub_0206143c(a, b, c, d, f);
        func_arm9_02061B58(f, e);
        if (g != 0) {
            func_arm9_02061B58(f, 0x100000);
        }
    }
    g_arm9_0214B148[f] = g;
}
