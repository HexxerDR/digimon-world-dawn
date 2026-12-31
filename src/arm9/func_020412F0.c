#include "types.h"
#include "arm9_j.h"

extern s32 func_arm9_02049800(void);
extern s32 func_arm9_0202EAFC(s32 a);
extern void sub_02066c44(u16);

void func_arm9_020412F0(void)
{
    u16 v = (u16)func_arm9_02049800();
    if (func_arm9_0202EAFC(0xc1d) != 0) {
        return;
    }
    sub_02066c44(v);
}
