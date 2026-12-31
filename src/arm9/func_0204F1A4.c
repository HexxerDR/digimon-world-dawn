#include "types.h"

extern u16 *sub_0204F4FC(s32);

s32 func_arm9_0204F1A4(u32 a, u32 b)
{
    s8 i;
    u16 *p;
    u16 f;
    for (i = 0; i < 0x18; i++) {
        p = sub_0204F4FC(i);
        f = *p;
        if ((f & 1) && (f & 4) && (f & 0x10) == 0 && p[1] == a && *((u8 *)p + 4) == b) {
            return i;
        }
    }
    return -1;
}
