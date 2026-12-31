#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern u8 data_02241CDC[];

void func_ov03_02241CF8(void)
{
    if (sub_0224aecc(1)) {
        return;
    }
    if (sub_0224aecc(0)) {
        return;
    }
    sub_02233b00(data_02241CDC);
}
