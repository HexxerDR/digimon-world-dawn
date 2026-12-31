#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern s32 sub_022387e4(void);

void func_ov03_0223847C(void)
{
    if (sub_0224bf18(2)) {
        sub_0222f838(0);
        return;
    }
    if (sub_022387e4() == 0) {
        return;
    }
    sub_0222f838(0);
}
