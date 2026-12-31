#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern s32 data_02253B50;
extern void sub_022441dc(s32);

void func_ov03_022443FC(s32 idx)
{
    u8 *p = (u8 *)data_02253B50 + (idx << 8);
    sub_02007528((s32)p, 0, 0xef);
    p[0xe7] = 0xff;
    sub_022441dc(idx);
}
