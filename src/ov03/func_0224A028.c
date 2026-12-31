#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern u8 data_0224A018[];
extern void sub_0200f730(s32, s32, s32, s32, u8 *, s32 *, s32);

s32 func_ov03_0224A028(s32 *a, s32 b, s32 c, s32 d)
{
    sub_0200f730(-1, c + a[0x28 / 4], b, d, data_0224A018, a, 1);
    return 6;
}
