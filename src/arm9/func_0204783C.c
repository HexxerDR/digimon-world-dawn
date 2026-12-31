#include "types.h"

extern s32 func_arm9_02049800(s32);
extern void sub_0204d030(s32);
extern s32 sub_0204d180(s32, s32, s32, s32, s32);
extern s8 g_arm9_0214AFF8[];

void func_arm9_0204783C(s32 p)
{
    s32 a = func_arm9_02049800(p);
    s32 b = func_arm9_02049800(p);
    s32 c = func_arm9_02049800(p);
    s32 d = func_arm9_02049800(p);
    s32 e = func_arm9_02049800(p);
    if (g_arm9_0214AFF8[7] != -1)
        sub_0204d030(g_arm9_0214AFF8[7]);
    g_arm9_0214AFF8[7] = sub_0204d180(a, b, c, d, e);
}
