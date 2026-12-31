#include "types.h"
#include "arm9_j.h"

s32 func_arm9_02049800(void);
s32 func_arm9_0202EAFC(s16 a);
void sub_020662A4(s32 a);

void func_arm9_02044FEC(void) {
    s32 v = func_arm9_02049800();
    if (func_arm9_0202EAFC(0xc1d) != 0) {
        return;
    }
    sub_020662A4(v);
}
