#include "types.h"

void func_ov03_0222B688(u8 *dst, u32 *src, u32 size)
{
    u32 i;

    for (i = 0; i < size; i += 4) {
        dst[i] = *src;
        dst[i + 1] = *src >> 8;
        dst[i + 2] = *src >> 16;
        dst[i + 3] = *src >> 24;
        src++;
    }
}
