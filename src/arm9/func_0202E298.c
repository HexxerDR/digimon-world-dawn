#include "types.h"
#include "arm9_j.h"
s32 sub_0202E370(s32 a, u16 b, s32 c, s16 d);
s32 func_arm9_0202E298(u32 a, s32 b) {
    if (b < 0) { b = 0; }
    if (b > 100) { b = 100; }
    return sub_0202E370(a, (~a) & 0x3f, b, 100 - b);
}
