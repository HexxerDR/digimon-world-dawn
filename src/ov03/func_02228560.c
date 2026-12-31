#include "types.h"

s32 func_02227F14(u16 v);
void func_02228010(void *a, void *b, s32 n);

void func_ov03_02228560(u8 *out, s32 a, s32 b, s32 c, s8 d, s8 e, void *p)
{
    *(u16 *)(out + 0) = func_02227F14(1);
    *(u16 *)(out + 2) = 0;
    *(u16 *)(out + 4) = 0;
    *(u16 *)(out + 6) = func_02227F14((u16)a);
    *(u16 *)(out + 8) = 0;
    *(u16 *)(out + 0xa) = func_02227F14((u16)b);
    *(u16 *)(out + 0xc) = func_02227F14((u16)c);
    out[0xe] = d;
    out[0xf] = e;
    func_02228010(out + 0x10, p, 8);
}
