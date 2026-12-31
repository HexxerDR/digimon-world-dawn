#include "types.h"

s32 func_0208DF10(void *ctx, s32 a, s32 b, s32 c, void *addr);

s32 func_ov03_0222DF9C(void *p0, void *p1, void *p2, s32 p3, s32 p4)
{
    s32 r = func_0208DF10(p0, p3, p4, 0, p1);
    if (r >= 0) {
        return r;
    }
    return -4;
}
