#include "types.h"
#include "ov03_h.h"
extern u8 data_ov003_02253ba0[];

u8 func_ov03_0224AECC(s32 which)
{
    u8 *p;
    if (which == 1) {
        p = *(u8 **)data_ov003_02253ba0;
    } else {
        p = *(u8 **)data_ov003_02253ba0 + 0xC;
    }
    return p[9];
}
