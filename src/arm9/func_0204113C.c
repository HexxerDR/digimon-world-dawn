#include "types.h"
#include "arm9_j.h"

extern void sub_02065c50(u8);

void func_arm9_0204113C(void)
{
    u8 v;
    s32 r;
    v = func_arm9_02049800();
    r = func_arm9_0202EAFC(0xc1d);
    if (r != 0) {
        return;
    }
    sub_02065c50(v);
}
