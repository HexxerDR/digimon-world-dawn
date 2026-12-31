#include "types.h"
#include "arm9_j.h"

s32 func_arm9_02049800(s32 a);
void sub_020660FC(u32 a, u16 b);

void func_arm9_02045018(s32 p) {
    s32 v = func_arm9_02049800(p);
    u16 w = (u16)func_arm9_02049800(p);
    sub_020660FC(v, w);
}
