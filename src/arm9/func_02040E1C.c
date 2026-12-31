#include "types.h"
#include "arm9_j.h"

extern s32 func_arm9_02049800(void);
extern s32 func_arm9_0202EAFC(s32 a);
extern void sub_020660e0(u16);

void func_arm9_02040E1C(void)
{
    u16 v = (u16)func_arm9_02049800();
    if (func_arm9_0202EAFC(0xc1d) != 0) {
        return;
    }
    sub_020660e0(v);
}
