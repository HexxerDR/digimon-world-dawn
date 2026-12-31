#include "types.h"
#include "arm9_ca.h"

extern u8 *func_arm9_02062338(s32);
extern void sub_02064800(s32, s32, s16, s16, s8);

void func_arm9_0204096C(s32 p)
{
    u16 a = func_arm9_02049800(p);
    u8 b = func_arm9_02049800(p);
    u16 c = func_arm9_02049800(p);
    s32 d = func_arm9_02049800(p);
    s32 e = func_arm9_02049800(p);
    s8 f = func_arm9_02049800(p);
    u8 *q = func_arm9_02062338(c);
    if (q == 0) {
        return;
    }
    sub_02064800(a, b, *(s16 *)(q + 2) + d, *(s16 *)(q + 6) + e, f);
}
