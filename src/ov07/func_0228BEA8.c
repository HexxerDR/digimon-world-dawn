#include "types.h"
#include "ov07_i.h"

void *func_0228C0B0(void);

void func_ov07_0228BEA8(u8 *p)
{
    s32 *src;
    s32 *dst;
    s32 i;
    src = func_0228C0B0();
    i = 0;
    do {
        dst = (s32 *)(*(u8 **)(p + 0x1c) + 0x234);
        dst[i] = src[i + 1];
        i++;
    } while (i < 5);
}
