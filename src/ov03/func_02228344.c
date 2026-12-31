#include "types.h"

s32 func_022282FC(void *ctx);

void func_ov03_02228344(void *ctx, u8 *dst, u8 *src, u32 n)
{
    u32 i;

    for (i = 0; i < n; i++) {
        u8 k = (u8)func_022282FC(ctx);
        dst[i] = k ^ src[i];
    }
}
