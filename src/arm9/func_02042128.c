#include "types.h"
#include "arm9_ca.h"

extern char g_arm9_020421BC[];
extern void sub_020505f8(u16, s32, s32, u16, u16);

void func_arm9_02042128(u8 *p)
{
    s32 a = func_arm9_02049800((s32)p);
    s32 b = func_arm9_02049800((s32)p);
    s32 c = func_arm9_02049800((s32)p);
    u8 *q;
    sub_020505f8(a, 0xffff, 0xffff, b, c + 1);
    q = sub_02082320(g_arm9_020421BC, 0xf000);
    *(s32 *)(q + 0x1c) = 0;
    *(u16 *)(q + 0x24) = *(u16 *)(p + 2);
    sub_0203e950(*(u16 *)(p + 2));
    func_arm9_0203EC50(p);
}
