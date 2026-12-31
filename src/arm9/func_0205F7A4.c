#include "types.h"
#include "arm9_cb.h"

extern void sub_0201a154(u16 *, s32, s32);

s32 func_arm9_0205F7A4(u16 *dst, u16 *src)
{
    s32 i;
    s32 n;
    sub_0201a154(dst, -1, 0x106);
    i = 0;
    n = 0;
    do {
        u16 v = src[i];
        if (v != 0xffff) {
            dst[n] = v - 0x121;
            n++;
        }
        i++;
    } while (i < 0x83);
    return (s16)n;
}
