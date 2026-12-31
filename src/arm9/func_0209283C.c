#include "types.h"

// Big-endian byte run to 32-bit words; the ROM listing is the reference (no template used)
void func_arm9_0209283C(u32 *dst, u8 *src, u32 n)
{
    u32 i;

    for (i = 0; i < n; i += 4) {
        *dst++ = ((u32)src[i] << 24) | ((u32)src[i + 1] << 16) | ((u32)src[i + 2] << 8) | src[i + 3];
    }
}
