#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern u8 *data_02253BD0;
extern s32 sub_0224aabc(s32);
extern void sub_0200748c(s32, s32, s32);

s32 func_ov03_0224C504(s32 a, s32 b)
{
    s32 r;
    u8 *p = data_02253BD0;
    r = sub_0224aabc(*(s32 *)(p + 0x800 + a * 4));
    sub_0200748c(b, r, 8);
    return r;
}
