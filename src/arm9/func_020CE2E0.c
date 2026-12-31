#include "types.h"

extern s32 sub_020ce040(s32, u8 *, u8 *, u8 *);
extern s32 sub_020cdf4c(s32, u8 *);

s32 func_arm9_020CE2E0(s32 a, u8 *b, u8 *c)
{
    u8 bufA[0x14];
    u8 bufB[0x14];
    s32 n;
    s32 x;
    float f;

    n = sub_020ce040(a, b, bufA, bufB);
    if (n == 0) {
        return -1;
    }
    x = sub_020cdf4c(a, c);
    if (x == n) {
        return 3;
    }
    f = (float)x / (float)n;
    if (f > 2.0f) {
        return 0;
    }
    if (f > 1.5f) {
        return 1;
    }
    if (f > 1.0f) {
        return 2;
    }
    if (f == 1.0f) {
        return 3;
    }
    if (f > 0.5f) {
        return 4;
    }
    return 5;
}
