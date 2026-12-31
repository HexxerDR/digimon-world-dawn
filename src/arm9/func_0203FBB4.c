#include "types.h"
#include "arm9_j.h"

extern s32 func_arm9_0202EAFC(s32 a);
extern s32 func_arm9_02049800(s32);
extern void sub_02061d5c(u16);

void func_arm9_0203FBB4(s32 p)
{
    u16 v;
    if (func_arm9_0202EAFC(0xc1d) != 0) {
        return;
    }
    v = (u16)func_arm9_02049800(p);
    sub_02061d5c(v);
}
