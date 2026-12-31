#include "types.h"
#include "ov03_h.h"

extern u8 *data_02253B88;
s32 sub_020131c0(void *);
void sub_02248db8(s32);

s32 func_ov03_0224878C(void)
{
    s32 r;
    r = sub_020131c0(data_02253B88 + 0x1e00);
    if (r == 2) {
        return 1;
    }
    sub_02248db8(r);
    return 0;
}
