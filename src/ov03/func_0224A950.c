#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern u8 *data_02253B98[];
extern s32 sub_0224a6b8(s32, s32, s32);
extern s32 sub_0224a620(s32, s32);

s32 func_ov03_0224A950(s32 a, s32 b, s32 c)
{
    s32 r = sub_0224a6b8(a, *(u16 *)(data_02253B98[a] + (b << 3)), c);
    sub_0224a9d0((void *)a, (void *)b, sub_0224a620(r, 0));
    return r;
}
