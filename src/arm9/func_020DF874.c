#include "types.h"
#include "arm9_cb.h"

extern u16 sub_020df96c(u16);

void func_arm9_020DF874(u16 *src, u16 *dst, u32 n)
{
    u16 j = 0;
    u16 i = 0;
    if (n == 0) {
        return;
    }
    do {
        dst[j] = sub_020df96c(src[i]);
        j = j + 1;
        i = i + 1;
    } while (i < n);
}
