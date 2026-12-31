#include "types.h"

extern s32 func_arm9_02049800(s32);
extern s32 func_arm9_02049880(s32);
extern s32 *sub_02032B4C(s32);
extern s32 sub_02060560(u16, s32, s32, u16);
extern void func_arm9_02061AA8(s32, s32);

void func_arm9_0203F74C(s32 p)
{
    u16 a;
    u16 d;
    s32 e;
    s32 b;
    s32 c;

    a = func_arm9_02049800(p);
    b = func_arm9_02049800(p);
    c = func_arm9_02049800(p);
    d = func_arm9_02049800(p);
    e = func_arm9_02049880(p);
    if (a >= 0x2710) {
        a = sub_02032B4C(a - 0x2710)[1];
    }
    func_arm9_02061AA8(sub_02060560(a, b, c, d), e);
}
