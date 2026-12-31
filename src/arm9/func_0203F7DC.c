#include "types.h"

extern s32 func_arm9_02049800(s32);
extern s32 func_arm9_02049880(s32);
extern s32 func_arm9_0202EAFC(s16);
extern s32 *sub_02032B4C(s32);
extern u16 sub_02060a74(u16, s32, s32, u16);
extern void func_arm9_02061B58(s32, s32);

void func_arm9_0203F7DC(s32 o) {
    u16 a;
    u16 d;
    s32 g;
    s32 b;
    s32 c;
    a = func_arm9_02049800(o);
    b = func_arm9_02049800(o);
    c = func_arm9_02049800(o);
    d = func_arm9_02049800(o);
    g = func_arm9_02049880(o);
    if (func_arm9_0202EAFC(0xc1d) == 0) {
        if (a >= 0x2710) {
            a = sub_02032B4C(a - 0x2710)[1];
        }
        func_arm9_02061B58(sub_02060a74(a, b, c, d), g);
    }
}


