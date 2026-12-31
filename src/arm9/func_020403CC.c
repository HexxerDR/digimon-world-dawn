#include "types.h"
#include "arm9_j.h"

s32 func_arm9_02049800(void);
s32 func_arm9_0202EAFC(s16 a);
void sub_020642B0(u16 a);

void func_arm9_020403CC(void) {
    u16 v = (u16)func_arm9_02049800();
    if (func_arm9_0202EAFC(0xc1d) != 0) {
        return;
    }
    sub_020642B0(v);
}
