#include "types.h"
#include "arm9_ca.h"

extern void sub_02066f54(u16, u16);

void func_arm9_02041938(s32 a)
{
    u16 x = func_arm9_02049800(a);
    u16 y = func_arm9_02049800(a);
    if (func_arm9_0202EAFC(0xc1d) != 0) {
        return;
    }
    sub_02066f54(x, y);
}
