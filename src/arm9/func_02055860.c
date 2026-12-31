#include "types.h"

extern u32 func_arm9_02055810(u8 *, s16);

s32 func_arm9_02055860(u8 *p, u32 b)
{
    s32 i = *(s16 *)(p + 0x76);
    u32 v = *(u32 *)(p + 0x9c);
    s32 n = 0;
    if (*(s16 *)(p + 0x52) <= i) {
        return 0;
    }
    while (i < 99) {
        if (b < v) {
            break;
        }
        b -= v;
        n++;
        v = func_arm9_02055810(p, i + 1);
        if (v == 0) {
            break;
        }
        i++;
    }
    return n;
}
