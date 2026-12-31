#include "types.h"
#include "arm9_j.h"

s32 sub_0205ecc8(u16 a, s32 b);
void sub_0203ec28(u16 a);

void func_arm9_02054050(u16 a) {
    s32 r = sub_0205ecc8(a, 1);
    if (r == 0) {
        return;
    }
    sub_0203ec28(a);
}
