#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern s32 sub_02248bb8(void);

void func_ov03_02248C2C(u16 *p)
{
    u16 v = p[1];
    if (v != 0) {
        sub_02248db8(v);
        sub_02248dd8(9);
        return;
    }
    if (sub_02248bb8() != 0) {
        return;
    }
    sub_02248dd8(9);
}
