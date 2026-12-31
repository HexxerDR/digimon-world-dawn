#include "types.h"
#include "arm9_j.h"

u16 sub_0204d86c(void);
void sub_0204cbb4(u16 a, u16 b, s32 c);

void func_arm9_0204D7F8(u16 a, u16 b) {
    s32 c = sub_0204d86c();
    sub_0204cbb4(a, b, c);
}
