#include "types.h"
#include "arm9_lib9.h"

extern u32 data_02129194;

u16 func_arm9_02082090(s32 n)
{
    u32 s;
    if (n <= 0) {
        n = 1;
    }
    s = data_02129194 * 7 + 5;
    data_02129194 = s;
    return (s >> 16) % (u32)n;
}
