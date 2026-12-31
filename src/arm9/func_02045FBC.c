#include "types.h"
#include "arm9_ca.h"

extern void func_022A4EB4(u8, u16, s32, s32);

void func_arm9_02045FBC(u8 *p)
{
    s32 a;
    s32 b;
    s16 c;
    func_arm9_0202EA00(0xc27);
    if (func_arm9_0202EAFC(0xc2a) != 0) {
        *(s32 *)(p + 0x18) -= 2;
    } else {
        a = func_arm9_02049800((s32)p);
        b = func_arm9_02049800((s32)p);
        c = (u16)func_arm9_02049800((s32)p);
        sub_0202a610(0xf);
        func_022A4EB4(*(u16 *)(p + 2), c, a, b);
    }
    func_arm9_0203EC50(p);
}
