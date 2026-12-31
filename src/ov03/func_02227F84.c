#include "types.h"

/* Thumb, CodeWarrior 1.2/sp2 family. Stores the low byte of the last argument through the pointer argument, then calls 0x0208DF10. */
s32 func_0208DF10(void *ctx, s32 a, s32 b, s32 c, u8 *p);

s32 func_ov03_02227F84(void *ctx, s32 a, s32 b, s32 c, u8 *p, s32 v) {
    *p = (u8)v;
    return func_0208DF10(ctx, a, b, c, p);
}
