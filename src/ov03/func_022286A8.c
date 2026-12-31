#include "types.h"

extern u8 *data_02251534;
extern u8 data_02250308[];

s32 func_02228004(void *p, s32 v, s32 n);
void func_02228010(void *a, void *b, s32 n);
s32 func_02227EB0(void *p);
s32 func_022281C8(void *a, s32 b, void *c, s32 d);
void func_02228560(u8 *out, s32 a, s32 b, s32 c, s8 d, s8 e, void *p);
s32 func_022284F8(void *a, void *b, s32 c, void *d);

s32 func_ov03_022286A8(void *a0, u8 *a1, void *a2)
{
    u8 *g = data_02251534;
    u8 buf[8];
    s32 c;

    func_02228004(g, 0, 0x5dc);
    func_02228010(buf, a1 + 0x10, 8);
    c = func_02227EB0(data_02250308);
    func_022281C8(buf, 8, data_02250308, c);
    func_02228560(g, 0x3000, 0, 0, 0, 0x11, buf);
    func_022284F8(g, (void *)0x18, 0, a2);
    return 0;
}
