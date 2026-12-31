#include "types.h"

void func_ov03_0222B658(u32 *dst, u8 *src, u32 size)
{
    u32 i;

    for (i = 0; i < size; i += 4) {
        *dst++ = (src[i + 3] << 24) | ((src[i + 2] << 16) | (src[i] | (src[i + 1] << 8)));
    }
}
