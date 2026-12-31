#include "types.h"
#include "arm9_cb.h"

void func_arm9_0207E10C(u8 *src, u8 *dst, u8 add, u32 n)
{
    u32 i = 0;
    if (i < n) {
        do {
            u8 b = *src;
            u8 lo, hi;
            i++;
            lo = b & 0xf;
            hi = b >> 4;
            *dst = lo;
            if (lo != 0) {
                *dst = *dst + add;
            }
            dst[1] = hi;
            if (hi != 0) {
                dst[1] = dst[1] + add;
            }
            dst += 2;
            src = src + 1;
        } while (i < n);
    }
}
