#include "types.h"

s32 func_ov03_02228D74(u8 *p, s32 n)
{
    s32 v = 0;
    s32 i = 0;
    u8 *q = p + (n - 1);

    for (i = 0; i < n; i++) {
        v = (v << 8) + *q--;
    }
    return v;
}
