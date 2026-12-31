#include "types.h"
#include "arm9_ca.h"

extern void sub_020537a0(s32);
extern u16 g_arm9_0214AFF8[];

void func_arm9_02042C20(u8 *p)
{
    s32 v = func_arm9_02049800((s32)p);
    sub_020537a0(0x14);
    func_arm9_0202EA00(0xc27);
    if (func_arm9_0202EAFC(0xc2a) != 0) {
        *(s32 *)(p + 0x18) -= 4;
        func_arm9_0203EC50(p);
        return;
    }
    if ((g_arm9_0214AFF8[6] & 2) == 0) {
        g_arm9_0214AFF8[6] |= 2;
        sub_02042ca8((s32)p, v);
        func_arm9_0202EA00(0xc28);
    }
}
