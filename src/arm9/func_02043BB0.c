#include "types.h"
#include "arm9_ca.h"

extern u8 g_arm9_0214AFF8[];

void func_arm9_02043BB0(s32 p)
{
    s32 a = func_arm9_02049800(p);
    s32 b = func_arm9_02049800(p);
    u16 f;
    if (func_arm9_0202EAFC(0xc27) != 0) {
        return;
    }
    f = *(u16 *)(g_arm9_0214AFF8 + 0xc);
    if (f & 2) {
        return;
    }
    *(u16 *)(g_arm9_0214AFF8 + 0xc) = f | 2;
    sub_02032B4C(a - 10000);
    sub_02042ca8(p, b);
    func_arm9_0202EA00(0xc2a);
}
