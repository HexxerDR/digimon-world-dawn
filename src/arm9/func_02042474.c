#include "types.h"
#include "arm9_j.h"

extern u16 sub_0203e6cc(s32, s32);

void func_arm9_02042474(u8 *p)
{
    s32 a;
    s32 idx;
    u16 r;
    a = func_arm9_02049880();
    idx = func_arm9_02049800(p);
    r = sub_0203e6cc(a, 0);
    ((u16 *)(p + 0x5c))[idx] = r;
}
