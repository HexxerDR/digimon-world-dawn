#include "types.h"
#include "arm9_ca.h"

extern void func_022A56DC(u32, s32, s32, s32);

void func_arm9_0204608C(u8 *p)
{
    s32 a = func_arm9_02049800((s32)p);
    s32 b = func_arm9_02049800((s32)p);
    u16 c = func_arm9_02049800((s32)p);
    sub_0202a610(0xf);
    func_022A56DC(*(u16 *)(p + 2) & 0xff, a, b, c);
    func_arm9_0203EC50(p);
}
