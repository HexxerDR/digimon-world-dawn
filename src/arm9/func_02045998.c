#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_020430F0[];
extern s32 g_arm9_021699FC;
extern u8 *func_arm9_02082478(s32);

void func_arm9_02045998(u8 *p)
{
    u8 *q = sub_02082320((char *)g_arm9_020430F0, 0x107);
    u8 *o = func_arm9_02082478(g_arm9_021699FC);
    s32 a = func_arm9_02049800((s32)p);
    s32 b = func_arm9_02049800((s32)p);

    s32 *x = sub_02032B4C(b);

    *(u16 *)(q + 0x28) = b + 0x5e6;
    *(u16 *)(q + 0x2a) = sub_020306ec(x[1]);
    *(s32 *)(q + 0x1c) = 0;
    *(s32 *)(q + 0x20) = 0;
    *(u16 *)(q + 0x24) = 0;
    *(u16 *)(q + 0x26) = a;
    q[0x32] = o[0x25];
    *(u16 *)(q + 0x30) = *(u16 *)(o + 0x2e);
    *(u16 *)(q + 0x64) = *(u16 *)(o + 0x26);
    *(u16 *)(q + 0x38) = *(u16 *)(p + 2);
    sub_0203e950(*(u16 *)(p + 2));
    sub_0203e8ec(-0x7fe3, 1);
    func_arm9_0203EC50(p);
}
