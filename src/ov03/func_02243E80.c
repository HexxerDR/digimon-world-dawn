#include "types.h"
#include "ov03_hb.h"

extern u8 *data_02253B4C;
extern u8 data_022500B8[];
extern s32 sub_0201a1c0(void *, void *, s32);

s32 func_ov03_02243E80(u8 **out)
{
    s32 n = 0;
    s32 i;
    u8 *p;
    *out = data_02253B4C + 0x1300;
    p = *out;
    for (i = 0; i < 0x14; i++) {
        if (sub_0201a1c0(p + 0x20, data_022500B8, 6) != 0) {
            n++;
        }
        p += 0x2a;
    }
    return n;
}
