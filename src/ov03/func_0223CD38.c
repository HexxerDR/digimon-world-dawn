#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern u16 data_02253AF0;

s32 func_ov03_0223CD38(s32 a)
{
    s32 i;
    s32 v = sub_02000d98(data_02253AF0, 0x1d);
    for (i = 0; i < 4; i++) {
        if (v == a) {
            return i;
        }
        v++;
    }
    return -1;
}
