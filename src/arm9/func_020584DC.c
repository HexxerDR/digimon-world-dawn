#include "types.h"
#include "arm9_ca.h"

extern u32 g_arm9_0211F530[];

s32 func_arm9_020584DC(u8 *p)
{
    s32 i;
    u32 sum;
    u32 m;
    u16 *h;
    s32 n;
    u32 j;
    sum = 0;
    i = 0;
    n = p[0x2c];
    m = 10000000;
    if (n > 0) {
        h = *(u16 **)(p + 0x58);
        do {
            sum += m * (h[i] - 1);
            m = m / 10;
            i++;
        } while (i < n);
    }
    for (j = 0; j < 4; j++) {
        if (sum == g_arm9_0211F530[j])
            return j;
    }
    return -1;
}



