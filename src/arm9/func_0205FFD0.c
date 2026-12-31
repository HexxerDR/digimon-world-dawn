#include "types.h"
#include "arm9_j.h"

void func_arm9_0205FFD0(s32 a, s32 b, u8 c)
{
    u32 r;
    r = func_arm9_02060024();
    if (r == 0) {
        return;
    }
    if (b < 0 || b >= 8) {
        return;
    }
    *(u8 *)(r + b + 0x4a) = c;
}
