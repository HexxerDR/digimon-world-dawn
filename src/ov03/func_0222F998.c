#include "types.h"
#include "ov03_hb.h"

extern u8 data_022539EC;
extern void sub_0224b1a0(s32);

s32 func_ov03_0222F998(void)
{
    if (data_022539EC == 0) {
        return 0;
    }
    sub_0224b1a0(1);
    data_022539EC = 0;
    return 1;
}
