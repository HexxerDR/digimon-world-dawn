#include "types.h"

extern s32 func_arm9_02049800(s32);
extern void sub_020648d8(s32, s32, s32, s32, s32);

void func_arm9_0204057C(s32 p)
{
    u16 a = func_arm9_02049800(p);
    u8 b = func_arm9_02049800(p);
    s32 c = func_arm9_02049800(p);
    s32 d = func_arm9_02049800(p);
    s8 e = func_arm9_02049800(p);
    sub_020648d8(a, b, c, d, e);
}
