#include "types.h"
#include "ov03_h.h"
#include "ov03_hb.h"

extern u8 data_02237338[];

void func_ov03_02237658(void)
{
    if (sub_0222f858() == -2) {
        return;
    }
    if (sub_022344a0() == 0) {
        return;
    }
    sub_0222f7e0();
    sub_02233b00(&data_02237338[0x304]);
}
