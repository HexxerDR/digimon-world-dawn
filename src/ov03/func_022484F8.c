#include "types.h"
#include "ov03_h.h"

extern u8 data_022484C4[];
void sub_02248dd8(s32);
s32 sub_02011bf8(void *);
void sub_02248db8(s32);

s32 func_ov03_022484F8(void)
{
    s32 r;
    sub_02248dd8(3);
    r = sub_02011bf8(data_022484C4);
    if (r == 2) {
        return 1;
    }
    sub_02248db8(r);
    return 0;
}
