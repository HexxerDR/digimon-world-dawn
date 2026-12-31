#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_02044A68[];

void func_arm9_02044868(u8 *p)
{
    u8 *o = sub_02082320((char *)g_arm9_02044A68, 0x107);
    s32 a;
    s32 b;

    *(s32 *)(o + 0x1c) = 0;
    a = func_arm9_02049800((s32)p);
    b = func_arm9_02049800((s32)p);
    *(u16 *)(o + 0x24) = ((u8 *)sub_02032B4C(a))[0x1d] * 6 + b / 10;
    *(u16 *)(o + 0x26) = func_arm9_02049800((s32)p);
    *(u16 *)(o + 0x28) = func_arm9_02049800((s32)p);
    *(u16 *)(o + 0x2a) = func_arm9_02049800((s32)p);
    *(u16 *)(o + 0x2c) = *(u16 *)(p + 2);
    sub_0203e950(*(u16 *)(p + 2));
    func_arm9_0203EC50(p);
}
