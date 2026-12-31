#include "types.h"

extern u8 data_02250308[];

s32 func_02227EB0(void *p);
s32 func_022281C8(void *a, s32 b, void *c, s32 d);
s32 func_02228020(void *p, s32 y, s32 n);
s32 func_02227EC4(u16 v);

s32 func_ov03_02228E70(u8 *a, u8 *b)
{
    s32 res = 0;
    s32 c;
    s32 v1;
    s32 v2;

    c = func_02227EB0(data_02250308);
    func_022281C8(b, 8, data_02250308, c);
    if (func_02228020(a, (s32)b, 6) != 0) {
        res = -1;
    } else {
        v1 = func_02227EC4(*(u16 *)(a + 6));
        v2 = func_02227EC4(*(u16 *)(b + 6));
        if (v1 + 1 != v2) {
            res = -2;
        }
    }
    return res;
}
