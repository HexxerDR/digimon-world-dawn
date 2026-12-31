#include "types.h"
#include "arm9_j.h"

s32 func_arm9_020357E8(s32 a, s32 b)
{
    b += 0x100;
    if (a == *(s16 *)(b + 0x3c) || a == *(s16 *)(b + 0x44) || a == *(s16 *)(b + 0x4c) || a == *(s16 *)(b + 0x54)) {
        return 1;
    }
    return 0;
}
