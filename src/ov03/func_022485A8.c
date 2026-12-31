#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern void sub_02247afc(void);
extern s32 sub_02248564(void);

void func_ov03_022485A8(u16 *p)
{
    u16 v = p[1];
    if (v != 0) {
        sub_02248db8(v);
        sub_02247afc();
        return;
    }
    if (sub_02248564() != 0) {
        return;
    }
    sub_02248dd8(9);
}
