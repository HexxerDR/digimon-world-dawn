#include "types.h"
#include "arm9_cb.h"

extern u16 func_arm9_020DF920(u16);

u16 *func_arm9_020DF8C8(u16 *src, u16 *dst, u32 n)
{
    u16 j = 0;
    u16 i = 0;
    if (n != 0) {
        do {
            dst[j] = func_arm9_020DF920(src[i]);
            j = j + 1;
            i = i + 1;
        } while (i < n);
    }
    return dst + j;
}
