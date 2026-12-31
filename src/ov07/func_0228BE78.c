#include "types.h"
#include "ov07_i.h"

void *func_02032DB8(s32);

void func_ov07_0228BE78(s32 *dst, s32 idx)
{
    s32 *src;
    s32 i;
    src = func_02032DB8(idx);
    for (i = 0; i < 3; i++) {
        dst[i] = src[i + 1];
    }
}
