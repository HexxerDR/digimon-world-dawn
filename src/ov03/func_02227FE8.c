#include "types.h"

/* Thumb, CodeWarrior 1.2/sp2 family. Stores the low byte of *q through p, then tail-passes to 0x0208DFC0. */
s32 sub_0208dfc0(void *ctx, s32 a, s32 b, s32 c, u8 *p);

s32 func_ov03_02227FE8(void *ctx, s32 a, s32 b, s32 c, u8 *p, s32 *q) {
    *p = (u8)*q;
    return sub_0208dfc0(ctx, a, b, c, p);
}
