#include "types.h"
#include "arm9_ca.h"

extern char g_arm9_02044C9C[];
extern u8 g_arm9_02044E64[];

void func_arm9_02044BE0(u8 *p)
{
    u8 *q;

    sub_020537a0(0x15);
    func_arm9_0202EA00(0xc27);
    if (func_arm9_0202EAFC(0xc2a) != 0) {
        *(s32 *)(p + 0x18) -= 2;
    } else {
        q = sub_02082320(g_arm9_02044C9C, 0x107);
        *(u8 **)(q + 0x10) = g_arm9_02044E64;
        *(s32 *)(q + 0x1c) = 0;
        *(u16 *)(q + 0x26) = func_arm9_02049800((s32)p);
        *(u16 *)(q + 0x28) = func_arm9_02049800((s32)p);
        *(u16 *)(q + 0x2a) = func_arm9_02049800((s32)p);
        *(u16 *)(q + 0x2c) = func_arm9_02049800((s32)p);
        q[0x68] = *(u16 *)(p + 2);
        sub_0203e950(*(u16 *)(p + 2));
    }
    func_arm9_0203EC50(p);
}
