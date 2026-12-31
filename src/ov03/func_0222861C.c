#include "types.h"

extern u8 data_0225154C[];

void func_02228010(void *a, void *b, s32 n);
s32 func_02227F14(u16 v);
s32 func_02227F2C(s32 w);

s32 func_ov03_0222861C(u8 *p)
{
    s16 k;
    s16 acc;
    s16 off;
    u8 *q;
    s32 tmp;
    s32 idx = 0x19;

    acc = 0;
    p[0] = ((s8 *)data_0225154C)[idx];
    p[1] = 1;
    k = (s16)*(s32 *)(data_0225154C + 4);
    func_02228010(p + 6, *(void **)data_0225154C, k);
    *(u16 *)(p + 2) = (u16)func_02227F14((u16)k);
    off = (s16)(((s16)(k + 6) + 1) / 2 * 2);
    *(u16 *)(p + 4) = (u16)func_02227F14((u16)off);
    acc += off;
    q = p + off;
    p[off] = 0x60;
    q[1] = 0;
    *(u16 *)(q + 4) = (u16)func_02227F14(0);
    tmp = func_02227F2C(0xe);
    func_02228010(q + 6, &tmp, 4);
    *(u16 *)(q + 2) = (u16)func_02227F14(4);
    acc += 10;
    return acc;
}
