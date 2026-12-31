#include "types.h"
#include "arm9_j.h"

extern s32 func_arm9_0202EAFC(s32 a);

s32 func_arm9_020330F0(s32 v)
{
    if (v >= 0x41 && v < 0x1f5) {
        return func_arm9_0202EAFC(v + 0x78f);
    }
    return 0;
}
