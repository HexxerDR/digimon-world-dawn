#include "types.h"
#include "arm9_j.h"

void sub_0202E2E8(u32 a, u16 b, s32 c, s16 d);

void func_arm9_0202E268(u32 a, s32 b) {
    if (b < 0) {
        b = 0;
    }
    if (b > 100) {
        b = 100;
    }
    sub_0202E2E8(a, (~a) & 0x3f, b, 100 - b);
}
