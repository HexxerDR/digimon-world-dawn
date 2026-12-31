#include "types.h"
#include "arm9_j.h"

void sub_0203d43c(void);
s32 sub_0203d4a0(s16 a, s16 b);
void func_arm9_0203D524(void);

s32 func_arm9_0203D818(s16 a) {
    s32 r;
    sub_0203d43c();
    r = sub_0203d4a0(9, a);
    func_arm9_0203D524();
    return r;
}
