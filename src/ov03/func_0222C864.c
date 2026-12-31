#include "types.h"

s32 func_0222CA28(void *p);
extern u32 data_0224EB8C[];
extern u32 data_0224D38C[];
extern u32 data_0224CF8C[];
extern u32 data_0224EF8C[];
extern u32 data_0224F38C[];

#define OV03_S(b) (data_0224EB8C[(b)] & 0xff)

#define OV03_MIX(W)                                                     \
    x = a[W];                                                           \
    a[W] = data_0224D38C[OV03_S(x & 0xff)]                              \
         ^ (data_0224CF8C[OV03_S((x >> 8) & 0xff)]                      \
         ^ (data_0224EF8C[OV03_S(x >> 24)]                              \
         ^ data_0224F38C[OV03_S((x >> 16) & 0xff)]));

s32 func_ov03_0222C864(u32 *a)
{
    s32 n;
    s32 i;
    s32 j;
    u32 tmp;
    u32 x;
    u32 *lo;
    u32 *hi;
    s32 v;

    n = func_0222CA28(a);
    i = 0;
    j = n * 4;
    if (j > 0) {
        lo = a;
        hi = a + j;
        do {
            tmp = lo[0];
            lo[0] = hi[0];
            hi[0] = tmp;
            tmp = a[i + 1];
            a[i + 1] = a[j + 1];
            a[j + 1] = tmp;
            tmp = a[i + 2];
            a[i + 2] = a[j + 2];
            a[j + 2] = tmp;
            tmp = a[i + 3];
            a[i + 3] = a[j + 3];
            a[j + 3] = tmp;
            lo += 4;
            i += 4;
            hi -= 4;
            j -= 4;
        } while (i < j);
    }

    for (v = 1; v < n; v++) {
        a += 4;
        OV03_MIX(0)
        OV03_MIX(1)
        OV03_MIX(2)
        OV03_MIX(3)
    }

    return n;
}
