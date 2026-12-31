#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern u8 data_022484C4[];
extern s32 sub_020114e4(u8 *, s32);
extern void sub_02247c4c(void);

s32 func_ov03_02248564(void)
{
    s32 r;
    sub_02248dd8(3);
    r = sub_020114e4(&data_022484C4[0x70], 0);
    if (r == 2) {
        return 1;
    }
    sub_02248db8(r);
    sub_02247c4c();
    return 0;
}
