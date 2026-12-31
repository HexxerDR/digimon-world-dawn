#include "types.h"
#include "arm9_j.h"

u16 sub_0204d85c(void);
void sub_0204cba0(u16 a, u16 b, s32 c);

void func_arm9_0204D7D4(u16 a, u16 b) {
    s32 c = sub_0204d85c();
    sub_0204cba0(a, b, c);
}
