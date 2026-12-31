#include "types.h"
#include "arm9_ca.h"

extern void sub_02066e84(u16, u16);

void func_arm9_02041804(s32 a)
{
    u16 x = func_arm9_02049800(a);
    u16 y = func_arm9_02049800(a);
    if (func_arm9_0202EAFC(0xc1d) != 0) {
        return;
    }
    sub_02066e84(x, y);
}
