#include "types.h"

void func_0201A154(void *p, s32 a, s32 n);
void func_0201A0E8(void *p, s32 r, s32 b);

s32 func_ov03_0222DD24(u8 *p, s32 a, s32 b, s32 c)
{
    s32 r6;
    u16 hw;
    u32 x;

    p[0] = 0;
    p[1] = 0;
    p[2] = 0;
    p[3] = 0;

    hw = (u16)a;
    x = ((hw >> 8) & 0xff) | ((hw << 8) & 0xff00);
    *(u16 *)p = (u16)x;

    r6 = ((c + 11) & ~7) - 4;

    hw = (u16)c;
    x = ((hw >> 8) & 0xff) | ((hw << 8) & 0xff00);
    *(u16 *)(p + 2) = (u16)x;

    p = p + 4;
    func_0201A154(p, 0, r6);
    func_0201A0E8(p, b, c);
    p = p + r6;
    return (s32)p;
}
