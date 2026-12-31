#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_0214AFF8[];

void func_arm9_02042BA0(s32 p)
{
    s32 a = func_arm9_02049800(p);
    u16 f;
    func_arm9_0202EA00(0xc27);
    if (func_arm9_0202EAFC(0xc2a) != 0) {
        *(s32 *)(p + 0x18) -= 4;
        func_arm9_0203EC50((void *)p);
        return;
    }
    f = *(u16 *)(g_arm9_0214AFF8 + 0xc);
    if (f & 1) {
        return;
    }
    *(u16 *)(g_arm9_0214AFF8 + 0xc) = f | 1;
    sub_02042ca8(p, a);
    func_arm9_0202EA00(0xc28);
}
