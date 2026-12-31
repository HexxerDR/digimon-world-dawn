#include "types.h"

extern u8 *data_02253AD4;

void func_ov03_02239094(s32 a, s32 b)
{
    u8 *g;
    u8 *x;
    u8 *e;
    u8 *q;
    u8 *r;
    s32 idx;
    s32 k;
    s32 m;

    g = data_02253AD4;
    if (a >= g[0x51]) {
        return;
    }
    idx = a * 0x2a;
    x = *(u8 **)g;
    e = x + idx;
    k = e[0x28];
    q = *(u8 **)(g + b * 4 + 0x10);
    *(u16 *)(q + 4) = (u16)((*(u16 *)(q + 4) & 0xFFFFFC00) | *(u16 *)(g + k * 2 + 0x42));

    g = data_02253AD4;
    x = *(u8 **)g;
    e = x + idx;
    m = *(u16 *)(e + 0x26);
    r = *(u8 **)(g + b * 4 + 0x24);
    *(u16 *)(r + 4) = (u16)((*(u16 *)(r + 4) & 0xFFFFFC00) | *(u16 *)(g + m * 2 + 0x48));
}
