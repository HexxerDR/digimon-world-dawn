#include "types.h"
#include "arm9_ca.h"

extern void func_02203CF0(s32, s32, s32);

void func_arm9_02040CB8(s32 p)
{
    s32 a = func_arm9_02049800(p);
    s32 b = func_arm9_02049800(p);
    s32 c = func_arm9_02049800(p);
    if (func_arm9_0202EAFC(0xc1d) != 0) return;
    func_02203CF0(a, b, c);
}
