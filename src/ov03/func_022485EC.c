#include "types.h"
#include "ov03_h.h"

extern u8 data_022485A8[];
void sub_02248dd8(s32);
s32 sub_02011de4(void *);
void sub_02248db8(s32);

s32 func_ov03_022485EC(void)
{
    s32 r;
    sub_02248dd8(3);
    r = sub_02011de4(data_022485A8);
    if (r == 2) {
        return 1;
    }
    sub_02248db8(r);
    return 0;
}
