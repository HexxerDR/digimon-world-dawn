#include "types.h"
#include "arm9_ca.h"

extern void func_022039EC(s32, s32, s32);

void func_arm9_02040C30(s32 p)
{
    s32 a = func_arm9_02049800(p);
    s32 b = func_arm9_02049800(p);
    s32 c = func_arm9_02049800(p);
    if (func_arm9_0202EAFC(0xc1d) != 0) return;
    func_022039EC(a, b, c);
}
