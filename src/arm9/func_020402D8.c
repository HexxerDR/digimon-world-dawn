#include "types.h"
#include "arm9_ca.h"

extern void func_022036B0(s32);
extern void sub_020479ac(s32, s32);
extern void sub_0203e8ec(s32, s16);

void func_arm9_020402D8(s32 a)
{
    s32 r4 = func_arm9_02049880();
    u16 h = func_arm9_02049800(a);
    func_022036B0(r4);
    sub_020479ac(a, r4);
    sub_0203e8ec(-0x7ff3, h);
}
