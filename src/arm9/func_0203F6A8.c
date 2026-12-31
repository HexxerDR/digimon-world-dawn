#include "types.h"

extern s32 func_arm9_02049800(s32);
extern s32 func_arm9_02049880(s32);
extern s32 func_arm9_0202EAFC(s16);
extern void func_02204760(s32, s32, s32, s32, s32, s32);
extern s32 g_arm9_0214B0C8[];

void func_arm9_0203F6A8(s32 o) {
    u16 a = func_arm9_02049800(o);
    s32 b = func_arm9_02049800(o);
    s32 c = func_arm9_02049800(o);
    s32 d = func_arm9_02049800(o);
    s32 e = func_arm9_02049800(o);
    u16 f = func_arm9_02049800(o);
    s32 g = func_arm9_02049880(o);
    if (func_arm9_0202EAFC(0xc1d) == 0) {
        func_02204760(a, b, c, d, e, f);
    }
    g_arm9_0214B0C8[a] = g;
}

