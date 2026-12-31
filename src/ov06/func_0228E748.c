#include "types.h"
#include "ov06_v.h"

extern void sub_0207eee8(s32, s32, s32, s32);

void func_ov06_0228E748(s32 a)
{
    if (a < 0 || a > 3) {
        return;
    }
    sub_0207eee8(0, 0xc, 0x20, 8);
}
