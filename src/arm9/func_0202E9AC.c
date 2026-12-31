#include "types.h"
#include "arm9_j.h"

u16 Rand(u16 n);

s32 func_arm9_0202E9AC(void) {
    s32 a = Rand(0xFFFF);
    s32 b = Rand(0xFFFF);
    return a * b;
}
