#include "types.h"
#include "arm9_j.h"

extern void sub_02065e58(s32);

void func_arm9_020411D0(void)
{
    s32 v;
    s32 r;
    v = func_arm9_02049800();
    r = func_arm9_0202EAFC(0xc1d);
    if (r != 0) {
        return;
    }
    sub_02065e58(v);
}
