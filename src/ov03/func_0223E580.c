#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern u8 data_0223E568[];

void func_ov03_0223E580(void)
{
    if (sub_0224aecc(1)) {
        return;
    }
    if (sub_0224aecc(0)) {
        return;
    }
    sub_02233b00(data_0223E568);
}
