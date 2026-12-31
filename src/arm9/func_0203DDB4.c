#include "types.h"

extern s32 g_arm9_020EF81C[];
extern u16 g_arm9_02101E88[];

s32 func_arm9_0203DDB4(u32 idx)
{
    u32 k;
    s16 *a;
    u16 *b;
    s32 *base;
    s16 tmp[8];
    base = g_arm9_020EF81C;
    a = tmp;
    b = g_arm9_02101E88;
    k = 3;
    do { u16 t0 = b[0], t1 = b[1]; b += 2; a[0] = t0; a[1] = t1; a += 2; } while (--k);
    a[0] = b[0];
    if (idx < 7) {
        return (s32)base + base[tmp[idx]];
    }
    return 0;
}
