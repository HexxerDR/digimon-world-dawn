#include "types.h"

extern u8 data_02251538[];

void func_02228474(void *p0, void *p1, s32 s, void *p3, void *p4, void *p5, s32 p6);
s32 func_02227F14(u16 v);
void func_02228010(void *a, void *b, s32 n);

void func_ov03_022285C0(s32 mode, u8 *a, u8 *b, s16 *c, u16 *out, void *d)
{
    if (mode == 1) {
        *out = 1;
        func_02228474(b, a + 4, *c, d, a + 2, data_02251538, 8);
        *(u16 *)a = func_02227F14(*(u16 *)c);
        *c = *c + 4;
    } else {
        func_02228010(a, b, *c);
    }
}
