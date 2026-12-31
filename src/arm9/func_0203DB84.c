#include "types.h"
#include "arm9_j.h"

s32 sub_0203dc4c(s16 a);
s32 sub_0203c5e8(s16 a);
void func_arm9_0203D840(u32 a, s32 b);

s32 func_arm9_0203DB84(s16 a, s16 b) {
    s32 r = sub_0203dc4c(a);
    u32 v = sub_0203c5e8(b);
    func_arm9_0203D840(v, r);
    return r;
}
