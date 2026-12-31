#include "types.h"

s32 func_ov03_0222DEDC(u8 *p, u32 *o1, u32 *o2)
{
    u32 sum;
    u16 hw;
    u32 x;
    u8 *end;
    u8 *cur;

    sum = 0;

    hw = *(u16 *)p;
    x = ((hw >> 8) & 0xff) | ((hw << 8) & 0xff00);
    *o1 = (u16)x;

    hw = *(u16 *)(p + 2);
    x = ((hw >> 8) & 0xff) | ((hw << 8) & 0xff00);
    *o2 = (u16)x;

    end = p + 6 + *o2;
    cur = p;
    while (cur < end) {
        sum += *cur;
        cur++;
    }

    hw = *(u16 *)end;
    x = ((hw >> 8) & 0xff) | ((hw << 8) & 0xff00);
    if ((u16)sum != (u16)x) {
        return 0;
    }
    return (s32)(p + 6);
}
