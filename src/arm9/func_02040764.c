#include "types.h"

extern s32 func_arm9_02049800(s32);
extern void func_022047F4(s32, s16 *, s16 *, s16 *, s16 *, s32);
extern void sub_02064800(s32, s32, s16, s16, s8);

void func_arm9_02040764(s32 p)
{
    s16 ve;
    s16 vc;
    s16 va;
    s16 v8;
    u16 a;
    u8 b;
    u16 c;
    s8 d;

    a = func_arm9_02049800(p);
    b = func_arm9_02049800(p);
    c = func_arm9_02049800(p);
    d = func_arm9_02049800(p);
    func_022047F4(c, &ve, &vc, &va, &v8, 0);
    ve = ve << 3;
    vc = vc << 3;
    va = va << 3;
    v8 = v8 << 3;
    va = va + 8;
    v8 = v8 + 8;
    sub_02064800(a, b, (va + ve) / 2, (v8 + vc) / 2, d);
}
