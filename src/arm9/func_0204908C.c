#include "types.h"
#include "arm9_ca.h"

extern void func_arm9_020490E4(void);

void func_arm9_0204908C(u8 *p)
{
    s32 v = func_arm9_02049800((s32)p);
    u8 *o = sub_02082320((char *)func_arm9_020490E4, 0x107);
    *(s32 *)(o + 0x1c) = 0;
    *(s32 *)(o + 0x20) = 0;
    *(s16 *)(o + 0x68) = v - 100;
    o[0x6a] = *(u16 *)(p + 2);
    sub_0203e950(*(u16 *)(p + 2) & 0xff);
    func_arm9_0203EC50(p);
}
