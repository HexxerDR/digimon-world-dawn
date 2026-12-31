#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern s32 sub_02243274(void);

void func_ov03_02243010(void)
{
    if (sub_0224bf18(2)) {
        sub_0222f838(0);
        return;
    }
    if (sub_02243274() == 0) {
        return;
    }
    sub_0222f838(0);
}
