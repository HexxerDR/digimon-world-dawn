#include "types.h"

s32 func_02227EC4(u16 v);
void func_02228010(void *a, u8 *b, s32 n);

s32 func_ov03_02228AFC(u8 *a0, void *a1)
{
    s32 r;
    u8 *p = a0 + 6;

    r = func_02227EC4(*(u16 *)(p + 2));
    if (r <= 0) {
        return -1;
    }
    if (p[0] != 0x70) {
        return -1;
    }
    func_02228010(a1, p + 6, r);
    return 0;
}
