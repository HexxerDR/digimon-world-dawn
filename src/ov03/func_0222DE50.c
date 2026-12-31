#include "types.h"

void func_0222DE88(u8 **cur, u8 *base, s32 a, s32 b);

void func_ov03_0222DE50(u8 *p, s32 a1, s32 a2)
{
    u8 *cur;
    u16 hw;
    s32 sw;

    cur = p + 8;
    hw = *(u16 *)p;
    sw = (s32)(u16)((((u16)hw >> 8) & 0xff) | ((hw << 8) & 0xff00));
    func_0222DE88(&cur, cur + sw, a1, a2);
}
