#include "types.h"
#include "arm9_j.h"

s32 func_arm9_020357C8(s32 p0, s32 b)
{
    b += 0x100;
    if (p0 == *(s16 *)(b + 0x2c) || p0 == *(s16 *)(b + 0x34)) {
        return 1;
    }
    return 0;
}
