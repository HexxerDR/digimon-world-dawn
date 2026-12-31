#include "types.h"

extern s32 g_arm9_020EF81C[];
extern u16 g_arm9_02101EA6[];

s32 func_arm9_0203DCD4(u32 idx)
{
    u32 k;
    s16 *a;
    u16 *b;
    s32 *base;
    s16 tmp[8];
    base = g_arm9_020EF81C;
    a = tmp;
    b = g_arm9_02101EA6;
    k = 4;
    do { u16 t0 = b[0], t1 = b[1]; b += 2; a[0] = t0; a[1] = t1; a += 2; } while (--k);
    if (idx < 8) {
        return (s32)base + base[tmp[idx]];
    }
    return 0;
}
