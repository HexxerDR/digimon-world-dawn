#include "types.h"
#include "arm9_ca.h"

extern char g_arm9_020468B8[];

void func_arm9_0204681C(u8 *p)
{
    u8 *q = sub_02082320(g_arm9_020468B8, 0x107);
    *(s32 *)(q + 0x1c) = 0;
    *(u16 *)(q + 0x68) = func_arm9_02049800((s32)p);
    *(u16 *)(q + 0x6a) = func_arm9_02049800((s32)p);
    *(u16 *)(q + 0x6c) = func_arm9_02049800((s32)p);
    *(u16 *)(q + 0x6e) = *(u16 *)(p + 2);
    func_arm9_0202EA00(0xc27);
    if (func_arm9_0202EAFC(0xc2a) != 0) {
        *(s32 *)(p + 0x18) -= 8;
    } else {
        sub_0203e950(*(u16 *)(p + 2));
    }
    func_arm9_0203EC50(p);
}
