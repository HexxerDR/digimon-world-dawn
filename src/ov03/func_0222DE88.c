#include "types.h"

s32 func_ov03_0222DE88(u8 **pp, u8 *lim, u32 *o1, u32 *o2)
{
    u8 *cur;
    u16 hw;
    u32 x;

    cur = *pp;
    if (cur >= lim) {
        return 0;
    }

    hw = *(u16 *)cur;
    x = ((hw >> 8) & 0xff) | ((hw << 8) & 0xff00);
    *o1 = (u16)x;

    hw = *(u16 *)(cur + 2);
    x = ((hw >> 8) & 0xff) | ((hw << 8) & 0xff00);
    *o2 = (u16)x;

    cur += 4;
    *pp = cur + ((((*o2) + 11) & ~7u) - 4);
    return (s32)cur;
}
