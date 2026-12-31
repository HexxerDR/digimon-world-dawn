#include "types.h"
#include "arm9_j.h"

s32 func_arm9_0202EAFC(s16 a);
void sub_02065f0c(void);

void func_arm9_02041208(void) {
    if (func_arm9_0202EAFC(0xc1d) == 0) {
        sub_02065f0c();
    }
}
