#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern u8 *data_02253B88;
extern s32 sub_020131cc(u8 *, s32);

s32 func_ov03_022487C8(void)
{
    s32 r;
    sub_02248dd8(6);
    r = sub_020131cc(data_02253B88 + 0x1e00, 0xd);
    if (r == 2) {
        return 1;
    }
    sub_02248db8(r);
    return 0;
}
